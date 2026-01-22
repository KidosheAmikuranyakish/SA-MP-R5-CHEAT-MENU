#pragma once
#include <iostream>
#include <Windows.h>


extern bool Console()
{
    FILE* FStream;
    AllocConsole();
    freopen_s(&FStream, "CONOUT$", "w", stdout);
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    return true;
}