#include "main.h"
#include <CGame.h>







DWORD WINAPI Main(LPVOID hModul) 
{
    Sleep(1000);

    std::srand(static_cast<unsigned int>(std::time(0)));
    do {
        Sleep(1500);
    } while (!GetModuleHandle(L"samp.dll"));

    while (!sampapi::v037r5::RefNetGame()) {
        Sleep(500);
    }

    if (sampapi::v037r5::RefNetGame())
    {
        auto createHook = new Hook(static_cast<HMODULE>(hModul));
        Console();
        MH_Initialize();

        // Custom HUD
        pHud = new Hud();

        //Initialize Config
        pConfig = new Config();

        //Aim
        pAiming = new Aiming();

        //pAuto PM
        pAutoPm = new AutoPm();

        // Raknet Hook
        pRakhook = new RakHook();

        createHook->installHook();
        //while (true)
        //{
          //  Sleep(1);
        //}
    }
    return 0x0;
}



BOOL WINAPI DllMain(HMODULE hinstDLL,  DWORD fdwReason, LPVOID lpReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls((HMODULE)hinstDLL);
        CreateThread(NULL, NULL, Main, hinstDLL, NULL, NULL);
    }
    return TRUE;
}