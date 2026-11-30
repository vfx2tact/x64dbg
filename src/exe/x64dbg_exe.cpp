/**
 @file x64dbg_exe.cpp

 @brief Implements the 64 debug executable class.
 */

#include <stdio.h>
#include <windows.h>
#include <memory>
#include "crashdump.h"
#include "../bridge/bridgemain.h"
#include "../bridge/startupargs.h"
#include "LoadResourceString.h"
#include "signaturecheck.h"

static bool IsJitLaunch()
{
    int argc = 0;
    auto argv = std::unique_ptr<wchar_t* [], decltype(&::LocalFree)>(CommandLineToArgvW(GetCommandLineW(), &argc), ::LocalFree);
    if(!argv)
        return false;
    for(int i = 1; i < argc; i++)
    {
        if(!wcscmp(argv[i], L"--"))
            break;
        if(!wcscmp(argv[i], L"-e") || !wcscmp(argv[i], L"-event"))
            return true;
    }
    return false;
}

/**
 @fn int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)

 @brief Window main.

 @param hInstance     The instance.
 @param hPrevInstance The previous instance.
 @param lpCmdLine     The command line.
 @param nShowCmd      The show command.

 @return An APIENTRY.
 */

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    // Session 0 has no interactive desktop, so a JIT launch for a crashing service
    // would leave the service suspended forever. Exiting lets the crash proceed.
    DWORD sessionId = 0;
    if(IsJitLaunch() && ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0)
    {
        OutputDebugStringW(L"[x64dbg] JIT launch in session 0 ignored, no interactive desktop.");
        return 1;
    }

    // Reference: https://www.trendmicro.com/pl_pl/research/23/b/investigating-the-plugx-trojan-disguised-as-a-legitimate-windows.html
    if(!InitializeSignatureCheck())
        MessageBoxA(nullptr, "Failed to initialize signature check.", "Error", MB_SYSTEMMODAL | MB_ICONERROR);

    CrashDumpInitialize();

    const auto startupOptions = ParseHostStartupOptions();

    BRIDGE_CONFIG config = {};
    if(!startupOptions.userDirectory.empty())
        config.szUserDirectory = startupOptions.userDirectory.c_str();
    const wchar_t* errormsg = BridgeInit(&config);
    if(errormsg)
    {
        MessageBoxW(0, errormsg, LoadResString(IDS_BRIDGEINITERR), MB_ICONERROR | MB_SYSTEMMODAL);
        return 1;
    }
    errormsg = BridgeStart();
    if(errormsg)
    {
        MessageBoxW(0, errormsg, LoadResString(IDS_BRIDGESTARTERR), MB_ICONERROR | MB_SYSTEMMODAL);
        return 1;
    }
    return 0;
}
