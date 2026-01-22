#pragma once
#include <d3d9.h>
#include <d3dx9.h>
#include "../imgui/imgui.h"
#include <Windows.h>
#include <iostream>
#include <stdlib.h>
#include <game_sa/CTheScripts.h>
#include "../Beststylesimgui.h"
#include "../game/sampinclude.h"
#include "../images/Stars.png.h"


class Hud
{
public:
	Hud()
	{

	}
	~Hud(){
		/*fist->Release();
		Unknown->Release();
		M4->Release();
		Kalashnikov47->Release();
		SawnNoff->Release();
		Mp5->Release();
		Shotgun->Release();
		CombatShotgun->Release();
		_9mm->Release();
		Silenced_9mm->Release();
		SniperRifle->Release();
		CountryRifle->Release();
		Camera->Release();
		Flowers->Release();
		DesertEagle->Release();
		DesertEagle->Release();*/

	}
	void RenderHud(LPDIRECT3DDEVICE9 pDevice);
	void SetRadarPosition(float x, float y);
	void SetRadarSize(float size_x, float size_y);
	void SetRadarOpacity(int opacity);

private:
	void InitFonts(LPDIRECT3DDEVICE9 pDevice);
	bool oneTime = false;
	ImFont* priceDown{ nullptr };

	//Icons
	IDirect3DTexture9* fist{ nullptr };
	IDirect3DTexture9* Unknown{ nullptr };
	IDirect3DTexture9* M4{ nullptr };
	IDirect3DTexture9* Kalashnikov47{ nullptr };
	IDirect3DTexture9* SawnNoff{ nullptr };
	IDirect3DTexture9* DesertEagle{ nullptr };

	IDirect3DTexture9* Mp5{ nullptr };
	IDirect3DTexture9* Shotgun{ nullptr };
	IDirect3DTexture9* CombatShotgun{ nullptr };
	IDirect3DTexture9* _9mm{ nullptr };
	IDirect3DTexture9* Silenced_9mm{ nullptr };
	IDirect3DTexture9* SniperRifle{ nullptr };
	IDirect3DTexture9* CountryRifle{ nullptr };
	IDirect3DTexture9* Camera{ nullptr };
	IDirect3DTexture9* Parachute{ nullptr };
	IDirect3DTexture9* Flowers{ nullptr };
	IDirect3DTexture9* Chainsaw{ nullptr };
	IDirect3DTexture9* NightStick{ nullptr };
	IDirect3DTexture9* Tec9{ nullptr };
	IDirect3DTexture9* Granada{ nullptr };
	IDirect3DTexture9* Uzi{ nullptr };


	IDirect3DTexture9* TextureStamina{ nullptr };
	IDirect3DTexture9* TextureArmor{ nullptr };
	IDirect3DTexture9* TextureHealth{ nullptr };

};

extern Hud* pHud;

