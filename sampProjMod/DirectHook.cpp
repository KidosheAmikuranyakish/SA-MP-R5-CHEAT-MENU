#include "DirectHook.h"
DirectHook* pDxHook;

LRESULT __stdcall DirectHook::OurWNDPROC(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	return pDxHook->oWndProc(hwnd,msg,wparam,lparam);
}
