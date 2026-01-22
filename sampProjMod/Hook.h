#include <Windows.h>
#include <iostream>
#include <d3d9.h>
#include <functional>
#include "include/MinHook.h"
#include "include/detours.h"

#include <dinput.h>
#pragma comment(lib,"Dinput8.lib")
#pragma comment(lib,"Dxguid.lib")


class Hook
{
public:
	Hook(HMODULE instance)
		:
		instance(instance)
	{

	}
	void installHook();
	void UninstallHook();
private:
	static 





	void CreateDevice(DWORD* vTable);
	void CreateDirectInput()
	{
		if (DirectInput8Create(instance, 0x0800, IID_IDirectInput8, (LPVOID*)&m_iDirectInput, NULL) != DI_OK)
		{
			std::cout << "Failed Creating Direct Input8" << '\n';
		}

		LPDIRECTINPUTDEVICE8 lpdiMouse;
		if (m_iDirectInput)
		{
			if (m_iDirectInput->CreateDevice(GUID_SysMouse, &lpdiMouse, NULL) != DI_OK)
			{
				m_iDirectInput->Release();
				std::cout << "Failed Creating Direct Input8 Device" << '\n';
			}
			uintptr_t vTable = *reinterpret_cast<uintptr_t*>(lpdiMouse);
			uintptr_t pFunction = vTable + 9 * sizeof(uintptr_t);
			uintptr_t aFunction = *reinterpret_cast<uintptr_t*>(pFunction);

			uintptr_t pFunction2 = vTable + 10 * sizeof(uintptr_t);
			uintptr_t pDeviceData = *reinterpret_cast<uintptr_t*>(pFunction2);



			vTable_dInput[0] = aFunction;
			vTable_dInput[1] = pDeviceData;

			std::cout << "Input8 Device Pointer " << std::hex << lpdiMouse << '\n';
			std::cout << "Input8 Device Vtable pointer " << std::hex << vTable << '\n';
			std::cout << "Input8 Device Function Pointer " << std::hex << pFunction << '\n';
			std::cout << "Input8 Device Function address " << std::hex << aFunction << '\n';
			std::cout << "Input8 Device State address " << std::hex << pDeviceData << '\n';
		}
	}
	DWORD vtable[3] = { 0 };
	DWORD vTable_dInput[3] = { 0 };
	HMODULE instance;
	IDirectInput8* m_iDirectInput = nullptr;
};
HRESULT WINAPI  My_Reset(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters);
HRESULT WINAPI My_Present(LPDIRECT3DDEVICE9 pDevice, const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion, HRESULT ret);
HRESULT WINAPI hkGetDeviceState(IDirectInputDevice8* Pthis, DWORD cbdata, LPVOID lpvdata);
HRESULT WINAPI hkGetDeviceData(DWORD cbObjectData,LPDIDEVICEOBJECTDATA rgdod,LPDWORD pdwInOut,DWORD dwFlags);

