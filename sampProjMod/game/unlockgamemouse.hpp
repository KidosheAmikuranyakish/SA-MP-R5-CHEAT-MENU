#pragma once
#include <Windows.h>

void PressEscKey() {
	INPUT inputs[2] = {};
	inputs[0].type = INPUT_KEYBOARD;
	inputs[0].ki.wVk = VK_ESCAPE;
	inputs[1].type = INPUT_KEYBOARD;
	inputs[1].ki.wVk = VK_ESCAPE;
	inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
	SendInput(2, inputs, sizeof(INPUT));
}

void PressF1Key() {
	INPUT inputs[2] = {};
	inputs[0].type = INPUT_KEYBOARD;
	inputs[0].ki.wVk = VK_F1;
	inputs[1].type = INPUT_KEYBOARD;
	inputs[1].ki.wVk = VK_F1;
	inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
	SendInput(2, inputs, sizeof(INPUT));
}

extern void pressSpace() {
	INPUT inputs[2] = {};
	inputs[0].type = INPUT_KEYBOARD;
	inputs[0].ki.wVk = VK_SPACE;
	inputs[1].type = INPUT_KEYBOARD;
	inputs[1].ki.wVk = VK_SPACE;
	inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
	SendInput(2, inputs, sizeof(INPUT));
}



void patchmem()
{
	uintptr_t Modulh = (uintptr_t)(GetModuleHandle(L"samp.dll"));
	DWORD oldprotect;
	const char* text = "";
	VirtualProtect((void*)(Modulh + 0x000EA470), sizeof(void*), PAGE_READWRITE, &oldprotect);
	memcpy((void*)(Modulh + 0x000EA470), text, sizeof(void*));
}


extern void unlockmouse(bool condition)
{
	uintptr_t Modulh = (uintptr_t)(GetModuleHandle(L"samp.dll"));
	uintptr_t addr1 = *(uintptr_t*)(Modulh + 0x0012E350);
	if (addr1 != NULL && !IsBadReadPtr((void*)addr1,sizeof(void*)))
	{
		uintptr_t addr2 = *(uintptr_t*)(addr1 + 0x30);
		if (addr2 != NULL)
		{
			if (condition)
			{
				patchmem();
				*(char*)(addr2 + 0x8C8) = 0x1;
			}
			else
			{
				PressEscKey();
			}
		}
	}
}

void showCursorMks(bool condition)
{
	uintptr_t Modulh = (uintptr_t)(GetModuleHandle(L"samp.dll"));
	uintptr_t addr1 = *(uintptr_t*)(Modulh + 0x0026EB68);
	if (addr1 != NULL)
	{
		if (condition)
		{
			*(char*)addr1 = 1;
		}
		else {
			PressEscKey();
		}
	}
}