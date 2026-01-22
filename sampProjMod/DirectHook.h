#pragma once
#include <Windows.h>
#include <iostream>
#include <d3d9.h>
#include <functional>
#include "include/detours.h"
#include <dinput.h>
#pragma comment(lib,"Dinput8.lib")
#pragma comment(lib,"Dxguid.lib")


class DirectHook
{
public:


	DirectHook ();
	~DirectHook();
private:
	HMODULE instance;

	typedef HRESULT(WINAPI* _Present)(LPDIRECT3DDEVICE9 pDevice, CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion);
	_Present OriginalPresent;


	typedef HRESULT(WINAPI* Reset_t)(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters);
	Reset_t OriginalReset;


	typedef HRESULT(WINAPI* GetDeviceState_t)(IDirectInputDevice8* Pthis, DWORD cbdata, LPVOID lpvdata);
	GetDeviceState_t oGetDeviceState = nullptr;


	typedef LRESULT(WINAPI* WndProc)(HWND, UINT, WPARAM, LPARAM);
	WndProc oWndProc = nullptr;
	static LRESULT WINAPI OurWNDPROC(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);


	typedef BOOL(WINAPI* tSetCursorPos)(int X, int Y);
	tSetCursorPos Original_SetCursorPos = nullptr;
};

extern DirectHook* pDxHook;
