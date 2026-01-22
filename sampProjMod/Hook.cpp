#include "Hook.h"
#include "drawMenu.h"
#include "game/unlockgamemouse.hpp"
#include "game/sampinclude.h"
#include "Custom_Hud/Hud.h"
#include <CHud.h>
#include <CRadar.h>


static bool open{ false };


//Present Directx
typedef HRESULT(WINAPI* _Present)(LPDIRECT3DDEVICE9 pDevice, CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion);
_Present OriginalPresent;

typedef HRESULT (WINAPI* Reset_t)(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters);
Reset_t OriginalReset;

typedef HRESULT (WINAPI* GetDeviceState_t)(IDirectInputDevice8* Pthis, DWORD cbdata, LPVOID lpvdata);
GetDeviceState_t oGetDeviceState = nullptr;

typedef HRESULT (WINAPI* GetDeviceData_t)(DWORD cbObjectData, LPDIDEVICEOBJECTDATA rgdod, LPDWORD pdwInOut, DWORD dwFlags);
GetDeviceData_t oGetDeviceData = nullptr;

//
//
//WndProc
typedef LRESULT(WINAPI* WndProc)(HWND, UINT, WPARAM, LPARAM);
WndProc oWndProc = (WndProc)0x747EB0;
LRESULT WINAPI OurWNDPROC(HWND, UINT, WPARAM, LPARAM);



typedef BOOL(WINAPI* tSetCursorPos)(int X, int Y);
tSetCursorPos Original_SetCursorPos = nullptr;



//hook show hud and hide
typedef int(__stdcall* onShowHUD_p)(int a1);
DWORD addrtohook1 = ((DWORD)(GetModuleHandleA("samp.dll") + 0xA1DB0));
onShowHUD_p onShowHUD = (onShowHUD_p)addrtohook1;
int __stdcall ourOnHud(int arg);


BOOL WINAPI hkSetCursorPos(int X, int Y)
{

	if (open)
		return TRUE;

	return Original_SetCursorPos(X,Y);
}


void Hook::installHook()
{
	this->CreateDirectInput();
	this->CreateDevice(vtable);
	OriginalPresent = reinterpret_cast<_Present>(vtable[1]); // Present

	OriginalReset = reinterpret_cast<Reset_t>(vtable[0]); // Reset



	if(!OriginalReset)
		reinterpret_cast<Reset_t>(vtable[0]);

	oGetDeviceState = reinterpret_cast<GetDeviceState_t>(vTable_dInput[0]);
	oGetDeviceData = reinterpret_cast<GetDeviceData_t>(vTable_dInput[1]);



	Original_SetCursorPos = (tSetCursorPos)(GetProcAddress(GetModuleHandle(L"user32.dll"), "SetCursorPos"));


	DetourRestoreAfterWith();
	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourAttach(&(PVOID&)OriginalPresent, (PVOID)&My_Present);
	DetourAttach(&(PVOID&)OriginalReset, (PVOID)&My_Reset);
	DetourAttach(&(PVOID&)oGetDeviceState, (PVOID)&hkGetDeviceState);
	DetourAttach(&(PVOID&)oGetDeviceData, (PVOID)&hkGetDeviceData);
	DetourAttach(&(PVOID&)Original_SetCursorPos, (PVOID)&hkSetCursorPos);
	DetourTransactionCommit();


	if (MH_CreateHook((void*)0x747EB0, (void*)OurWNDPROC, (void**)&oWndProc)) {
		MessageBox(GetActiveWindow(), L"Failed hooking..",
			L"...", 0);
	}

	if (MH_CreateHook((void*)addrtohook1, (void*)ourOnHud, (void**)&onShowHUD)) {
		MessageBox(GetActiveWindow(), L"Failed hooking..",
			L"...", 0);
	}


	MH_EnableHook((void*)0x747EB0);
}

void Hook::UninstallHook()
{
	DetourRestoreAfterWith();
	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourDetach(&(PVOID&)OriginalPresent, (PVOID)&My_Present);
	DetourDetach(&(PVOID&)OriginalReset, (PVOID)&My_Reset);
	DetourDetach(&(PVOID&)Original_SetCursorPos, (PVOID)&hkSetCursorPos);

	DetourTransactionCommit();

	MH_DisableHook(MH_ALL_HOOKS);
	MH_Uninitialize();
}

D3DPRESENT_PARAMETERS pParams;

//Creating Directx Device
void Hook::CreateDevice(DWORD * vTable)
{
	LPDIRECT3D9 mD3D = NULL;
	mD3D = Direct3DCreate9(D3D_SDK_VERSION);
	if (mD3D != NULL)
	{

		ZeroMemory(&pParams, sizeof(pParams));
		pParams.Windowed = TRUE;
		pParams.BackBufferFormat = D3DFMT_UNKNOWN;
		pParams.SwapEffect = D3DSWAPEFFECT_DISCARD;
		LPDIRECT3DDEVICE9 pDevice;
		if (FAILED(mD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, GetDesktopWindow(), D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pParams, &pDevice)))
			MessageBox(GetActiveWindow(), L"ERROR: LPDIRECT3DDEVICE9", L"<mD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, GetDesktopWindow(), D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pParams, &pDevice)>",MB_OK);
		

		void** vtbl = *(void***)pDevice;

		vTable[0] = (DWORD_PTR)vtbl[16]; 
		vTable[1] = (DWORD_PTR)vtbl[17]; 
		vTable[2] = (DWORD_PTR)vtbl[42]; 

	}
	else
		MessageBox(GetDesktopWindow(),L"Failed during Directx Device Creation", L"Was Failed", MB_OK | MB_ICONINFORMATION);
}




HRESULT WINAPI My_Present(LPDIRECT3DDEVICE9 pDevice, const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion, HRESULT ret)
{
	if(pDevice == nullptr)
		return OriginalPresent(pDevice, pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);



	
	if (sampapi::v037r5::RefNetGame()->GetState() != sampapi::v037r5::CNetGame::GAME_MODE_CONNECTED
		&& sampapi::v037r5::RefNetGame()->GetState() != sampapi::v037r5::CNetGame::GAME_MODE_WAITJOIN)
	{
		static ULONGLONG lastAttempt = 0;
		ULONGLONG now = GetTickCount64();

		auto pClient = sampapi::v037r5::RefNetGame()->m_pRakClient;

		if (now - lastAttempt >= 917)
		{

			sampapi::v037r5::RefNetGame()->m_lastConnectAttempt = 0;
			sampapi::v037r5::RefNetGame()->Connect(); 
			lastAttempt = now;
		}
	}
	

	/*
	if (sampapi::v037r5::RefNetGame()->GetState() != sampapi::v037r5::CNetGame::GAME_MODE_CONNECTED
		&&
		sampapi::v037r5::RefNetGame()->GetState() != sampapi::v037r5::CNetGame::GAME_MODE_WAITJOIN)
	{
	
		static ULONGLONG last = 0;
		ULONGLONG now = GetTickCount64();

		if (now - last >= 712) 
		{
			sampapi::v037r5::RefNetGame()->m_lastConnectAttempt = 0; 
			sampapi::v037r5::RefNetGame()->Connect();                
			last = now; 
		}
	}*/


	if (GetAsyncKeyState(VK_INSERT) & 1) {
		if(!open)
			sampapi::v037r5::RefGame()->SetCursorMode(3, 0);
		if (open)
		{
			sampapi::v037r5::RefGame()->SetCursorMode(0, TRUE);
			sampapi::v037r5::RefGame()->m_nCursorMode = 0;
			ImGui::GetIO().MouseDrawCursor = false;
			SetCursor(NULL);
			ShowCursor(FALSE);
		}
		open = !open;
	}


	// force weather
	*(uint8_t*)0xC8131C = 0;
	*(uint8_t*)0xC81320 = 0;



	if (pConfig->max_Stats)
	{
		*(char*)0xB7CEE4 = 1;
		*(float*)0xB794C4 = 10000.f;
		*(DWORD*)0xB790A0 = 10000;
		*(DWORD*)0xB7919C = 10000;
		*(DWORD*)0xB791B4 = 10000;
		*(DWORD*)0xB791B8 = 10000;
		*(DWORD*)0xB791C4 = 10000;
		*(float*)0x00B79480 = 10000.f;   // Respect

		// Weapon skills (floats)
		*(float*)0x00B79494 = 10000.f; // Pistol
		*(float*)0x00B79498 = 10000.f; // Silenced pistol
		*(float*)0x00B7949C = 10000.f; // Desert eagle
		*(float*)0x00B794A0 = 10000.f; // Shotgun
		*(float*)0x00B794A4 = 10000.f; // Sawn-off shotgun
		*(float*)0x00B794A8 = 10000.f; // Combat shotgun
		*(float*)0x00B794AC = 10000.f; // Machine pistol
		*(float*)0x00B794B0 = 10000.f; // SMG
		*(float*)0x00B794B4 = 10000.f; // AK47
		*(float*)0x00B794B8 = 10000.f; // M4
		*(float*)0x00B794BC = 10000.f; // Rifle
		// Skills (DWORDs)
		*(DWORD*)0x00B790A0 = 10000; // Driving
		*(DWORD*)0x00B7919C = 10000; // Flying
		*(DWORD*)0x00B791B4 = 10000; // Bike
		*(DWORD*)0x00B791B8 = 10000; // Cycling
		*(DWORD*)0x00B791C4 = 10000; // Luck at gambling

		// Gambling skill (float)
		*(float*)0x00B794C4 = 10000.f;
	}


	/*
		FILL WITH NOP
		samp.dll+A0AC4
		gta_sa.exe+12D168
	*/


	if (!GetAsyncKeyState(VK_F8))
	{
		DrawMenu(pDevice, open);
	}


	ImGui_ImplDX9_InvalidateDeviceObjects();
	return OriginalPresent(pDevice, pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
}

HRESULT __stdcall hkGetDeviceState(IDirectInputDevice8* Pthis, DWORD cbdata, LPVOID lpvdata)
{
	HRESULT result = oGetDeviceState(Pthis, cbdata, lpvdata);
	if (result == DI_OK)
	{
		if (open)
		{
			ZeroMemory(lpvdata, sizeof(DIMOUSESTATE2));
		}
	}
	return result;
}

HRESULT __stdcall hkGetDeviceData(DWORD cbObjectData, LPDIDEVICEOBJECTDATA rgdod, LPDWORD pdwInOut, DWORD dwFlags)
{
	HRESULT res = oGetDeviceData(cbObjectData, rgdod, pdwInOut, dwFlags);

	std::cout << "hkGetDeviceData" << '\n';

	return res;
}


HRESULT WINAPI My_Reset(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
{
	ImGui_ImplDX9_InvalidateDeviceObjects();


	HRESULT hr = OriginalReset(pDevice, pPresentationParameters);
	if (hr == D3DERR_INVALIDCALL)
		IM_ASSERT(0);
	ImGui_ImplDX9_CreateDeviceObjects();
	return hr;
}


int __stdcall ourOnHud(int arg)
{
	*(int*)&arg = 1;
	*(char*)0xBA6769 = 0x1;
	return 1;
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);


LRESULT WINAPI OurWNDPROC(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam);
	return oWndProc(hwnd, msg, wparam, lparam);
}
