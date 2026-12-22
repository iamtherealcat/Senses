#include "../ui/screen.hpp"
#include "../platform/dx11/render.hpp"
#include "../../tests/replay.hpp"
#include "../../tests/interactions.hpp"
#include "../platform/dx11/mesh.hpp"

#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <windows.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND,UINT,WPARAM,LPARAM);
namespace {
using namespace studio;

LRESULT CALLBACK WindowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    if(ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(hwnd,msg,wp,lp)) return 1;
    if(msg==WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}

Fonts LoadFonts(HINSTANCE instance) {
    Fonts fonts{};
    auto* atlas=ImGui::GetIO().Fonts;
    static const ImWchar symbols[]{0xf000,0xf8ff,0};
    constexpr float sizes[]={17,19,20,24,32,18};
    for(int i=0;i<6;++i) {
        HRSRC info=FindResourceW(instance,MAKEINTRESOURCEW(101+i),RT_RCDATA);
        if(!info)return {};
        const auto size=SizeofResource(instance,info);
        auto* bytes=LockResource(LoadResource(instance,info));
        if(!bytes)return {};
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas=false;
        cfg.OversampleH=3;
        cfg.OversampleV=2;
        cfg.RasterizerMultiply=i==3?1.f:1.03f;
        fonts[i]=atlas->AddFontFromMemoryTTF(bytes,static_cast<int>(size),sizes[i],&cfg,i==4?symbols:atlas->GetGlyphRangesCyrillic());
    }
    return fonts;
}


int Run(HINSTANCE instance,std::wstring_view mode){
    bool replay=mode==L"--replay",capture=mode==L"--capture",smoke=mode==L"--smoke";
    bool inputs=mode==L"--input-test";
    bool compare=mode==L"--compare";
    bool compositor=mode==L"--window-test";
    bool test=replay||capture||smoke||inputs||compare||compositor;
    tests::Route route;
    float scale=1.f;
    ImGui_ImplWin32_EnableDpiAwareness();
    WNDCLASSEXW wc{};
    wc.cbSize=sizeof(wc);wc.lpfnWndProc=WindowProc;wc.hInstance=instance;
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.lpszClassName=L"SensesPreview";
    if(!RegisterClassExW(&wc))return 1;
    HWND hwnd=CreateWindowExW(test&&!compositor?0:WS_EX_NOREDIRECTIONBITMAP,wc.lpszClassName,L"Senses",WS_POPUP|WS_MINIMIZEBOX|WS_SYSMENU,
        (GetSystemMetrics(SM_CXSCREEN)-W)/2,(GetSystemMetrics(SM_CYSCREEN)-H)/2,W,H,nullptr,nullptr,instance,nullptr);
    if(!hwnd)return 1;
    dx11::Render render;
    if(!render.Init(hwnd,!test||compositor))return 2;
    ImGui::CreateContext();
    auto& io=ImGui::GetIO();
    io.IniFilename=io.LogFilename=nullptr;
    ImGui::GetStyle().MouseCursorScale=1.27f;
    auto fonts=LoadFonts(instance);
    for(auto* f:fonts)if(!f)return 3;
    if(!ImGui_ImplWin32_Init(hwnd)||!ImGui_ImplDX11_Init(render.device.Get(),render.context.Get()))return 4;
    Screen menu(fonts);
    dx11::Silk shader;
    if(!shader.setup(render,menu.effect))return 12;
    dx11::MeshRenderer projection;
    if(!projection.setup(instance,render,menu.effect))return 13;
    if(!test){
        wchar_t data[32768];
        DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",data,32768);
        if(n&&n<32768)menu.store.init(std::filesystem::path(data)/L"Code Engine"/L"Senses");
        RECT area{};SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);
        menu.cfg.val[Size]=std::clamp(floorf(100.f*std::min(float(area.right-area.left)/W,float(area.bottom-area.top)/H)),80.f,100.f);
        menu.zoom=menu.cfg.val[Size]*.01f;
    }
    std::ofstream trace;
    if(inputs){
        std::filesystem::create_directories("work");
        trace.open("work/input.csv");
        trace<<"frame,tab,actions,open,held,page,theme,scale,vertices,scroll,light,model,uniform,yaw,mask,speed,flags,side4,side5,drawer,fov,hit,delay\n";
    }
    bool running=true,moving=false;
    POINT offset{};
    int status=0;
    if(capture)std::filesystem::create_directories("work/previews");
    for(int i=test?tests::start:0;running&&!menu.close&&(!test||i<=tests::last);++i){
        if(!test && !render.Wait()){status=8;break;}
        MSG msg{};
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
            if(msg.message==WM_QUIT)running=false;
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        if(!running)break;
        if(!test&&IsIconic(hwnd)){WaitMessage();continue;}
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        if(test){
            io.DeltaTime=1.f/60;io.MouseDrawCursor=replay||compare;
            io.ConfigInputTrickleEventQueue=false;
            io.ClearEventsQueue();io.AddFocusEvent(true);
            route.step(io,i);
        }
        if(compositor){
            if(i==480)menu.cfg.val[Size]=119;
            if(i==505)menu.cfg.val[Size]=80;
            if(i==525)menu.cfg.val[Size]=104;
            if(i==545)menu.select(Visuals);
            if(i==592)menu.stage(Warning,Aim);
            if(i==605)menu.popup=false;
        }
        if(!test||compositor){
            if(fabsf(menu.zoom-scale)>.001f && !io.MouseDown[0]){
                scale=menu.zoom;
                int width=int(W*scale+.5f),height=int(H*scale+.5f);
                RECT pos{};GetWindowRect(hwnd,&pos);
                SetWindowPos(hwnd,nullptr,std::max(0L,pos.left+(pos.right-pos.left-width)/2),std::max(0L,pos.top+(pos.bottom-pos.top-height)/2),width,height,SWP_NOZORDER|SWP_NOACTIVATE);
                if(!render.Resize(width,height))return 18;
            }
            io.DisplaySize={float(W),float(H)};
            io.DisplayFramebufferScale={1,1};
            if(!test&&scale!=1 && ImGui::IsMousePosValid()){
                POINT cursor{};GetCursorPos(&cursor);ScreenToClient(hwnd,&cursor);ImVec2 mouse(float(cursor.x),float(cursor.y));
                io.AddMousePosEvent(mouse.x/scale,mouse.y/scale);
                io.ConfigInputTrickleEventQueue=false;
            }
        }
        ImGui::NewFrame();
        if(!test&&io.KeyCtrl&&io.MouseWheel)menu.cfg.val[Size]=std::clamp(menu.cfg.val[Size]+io.MouseWheel*5.f,80.f,170.f);
        menu.framebuffer=scale;menu.draw();
        if(inputs){
            const auto& c=menu.cfg;
            unsigned long long flags=0;
            for(int j=0;j<OptionCount;j++)if(c.enabled[j])flags|=1ull<<j;
            trace<<i<<','<<menu.tab<<','<<menu.actions<<','<<menu.open<<','<<menu.held<<','<<menu.page<<','<<menu.accent<<','<<menu.zoom<<','
                <<menu.dl->VtxBuffer.Size<<','<<menu.scroll[2]<<','<<menu.light<<','<<c.model<<','<<c.uniform<<','<<menu.angle<<','<<c.mask<<','<<c.val[Speed]
                <<','<<flags<<','<<c.side[4]<<','<<c.side[5]<<','<<menu.drawer<<','<<c.val[Fov]<<','<<c.val[Hit]<<','<<c.val[Delay]<<'\n';
        }
        ImGui::Render();
        // This backend predates support for DisplayFramebufferScale. Convert once, including clip rectangles.
        if((!test||compositor) && scale!=1.f){
            ImDrawData* data=ImGui::GetDrawData();
            data->DisplaySize={roundf(W*scale),roundf(H*scale)};
            data->ScaleClipRects({scale,scale});
            for(int j=0;j<data->CmdListsCount;++j){
                for(auto& v:data->CmdLists[j]->VtxBuffer){v.pos.x*=scale;v.pos.y*=scale;}
            }
        }
        if(compositor){
            render.Draw();
            if(!render.Present()){status=221;break;}
            if((i==500&&fabsf(scale-1.19f)>.001f)||(i==520&&fabsf(scale-.8f)>.001f)||
               (i==560&&fabsf(scale-1.04f)>.001f)){status=222;break;}
            if(i==620)break;
        }else if(test){
            if((smoke||inputs)&&!tests::check(menu,i)){status=10000+i;break;}
            if(replay||compare){
                render.Draw();
                if(!render.Capture(0,0,W,H)){status=6;break;}
            }else if(capture||smoke){
                if(tests::snapshot(i)){
                    render.Draw();
                    if(capture&&!render.Capture(0,0,W,H,std::filesystem::path("work/previews")/(std::to_string(i)+".png")))status=7;
                }
            }
        }else{
            if(menu.mini){ShowWindow(hwnd,SW_MINIMIZE);menu.mini=false;}
            if(menu.drag){
                RECT rect{};GetWindowRect(hwnd,&rect);GetCursorPos(&offset);
                offset.x-=rect.left;offset.y-=rect.top;moving=true;
            }
            if(!io.MouseDown[0])moving=false;
            if(moving){
                POINT p{};GetCursorPos(&p);
                SetWindowPos(hwnd,nullptr,p.x-offset.x,p.y-offset.y,0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
            }

            render.Draw();
            if(!render.Present()){status=8;break;}
            if(!i)ShowWindow(hwnd,SW_SHOW);
        }
    }
    if(test&&!compositor&&!compare&&!status&&(menu.actions<3||menu.close))status=17;
    if(inputs&&!status)status=tests::interactions(fonts,menu.effect);
    ImGui_ImplDX11_Shutdown();ImGui_ImplWin32_Shutdown();ImGui::DestroyContext();
    if(IsWindow(hwnd))DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName,instance);
    return status;
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR args,int){
    if(FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)))return 1;
    int result=Run(instance,args);CoUninitialize();return result;
}
