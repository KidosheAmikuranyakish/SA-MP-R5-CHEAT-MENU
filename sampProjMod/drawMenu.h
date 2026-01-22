#pragma once
#include <Windows.h>
#include <d3d9.h>
#include <d3dx9.h>
#include "imgui/imgui.h"
#include "imgui/imgui_impl_dx9.h"
#include "imgui/imgui_impl_win32.h"
#include "game/memorysa.hpp"
#include "Esp/CEsp.h"
#include "maths/maths.h"
#include "espview.h"
#include "game/sampmemory.hpp"
#include "Beststylesimgui.h"
#include "menuvariables.h"
#include "game/sampinclude.h"
#include "game/unlockgamemouse.hpp"
#include "Aim/Aiming.h"
#include <memory>
#include "fonts/fonts.tff.h"
#include "Custom_Hud/CustomChat.h"
#include "images/Stars.png.h"
#include "Macros/AutoPm.h"
#include "custom_Hud/Hud.h"
#include "utils/obfuscate.h"


int delay = 899;



void sendCmdOpen();
void acceptCorridaUber(int action = 0);
void correrRapidao();
void updateCanDraw();
void spawnEach200();
void safeReconnect(int ms = 1500);






ImFont* font{ nullptr };
ImFont* SnowFont{ nullptr };
ImFont* GtaWeap3_font{ nullptr };
ImTextureID* texture{ nullptr };

IDirect3DTexture9* TitleLogo = nullptr;
IDirect3DTexture9* Separator_ImgT = nullptr;


void ewnr(LPDIRECT3DDEVICE9 pDevice)
{
	static int init{ 0 };
	if (init == 0)
	{
		Espki = new Esp::CEsp(pDevice);
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		font = ImGui::GetIO().Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\impact.ttf", 13.0f, NULL, ImGui::GetIO().Fonts->GetGlyphRangesDefault());
		SnowFont = io.Fonts->AddFontFromMemoryTTF(&pricedown, pricedownSize, 32.f);
		ImGui_ImplWin32_Init(FindWindowA("Grand theft auto San Andreas",NULL));
		ImGui_ImplDX9_Init(pDevice);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, TitleImg,
			sizeof(TitleImg), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &TitleLogo);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, SeparatorImage,
			sizeof(SeparatorImage), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &Separator_ImgT);

		init = 1911;
	}
}

static float radiusfov = 190.f;








extern inline void DrawMenu(LPDIRECT3DDEVICE9 pDevice, bool condition) 
{


	if (GetAsyncKeyState(VK_ADD) & 0x1)
		acceptCorridaUber(0);

	if (GetAsyncKeyState(VK_SUBTRACT) & 0x1)
		acceptCorridaUber(1);


	static DWORD lasTick;
	ewnr(pDevice);
	ImGui_ImplDX9_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	ImGui::GetIO().MouseDrawCursor = condition;


	if (sampapi::v037r5::RefNetGame()->GetState() == 5 && pConfig->Id_Reconnect != -1)
	{
		if (!sampapi::v037r5::RefNetGame()->GetPlayerPool()->IsConnected(pConfig->Id_Reconnect) && sampapi::v037r5::RefNetGame()->GetPlayerPool()->m_localInfo.m_nId != pConfig->Id_Reconnect)
		{
			safeReconnect();
		}
	}

	pHud->SetRadarSize(pConfig->RadarSize_X, pConfig->RadarSize_Y);
	pHud->SetRadarOpacity(pConfig->Radar_Opacity);
	if (pConfig->RadarX > 0.f || pConfig->RadarY > 0.f)
	{
		pHud->SetRadarPosition(pConfig->RadarX, pConfig->RadarY);
	}


	//variables
	static bool checkline = false;
	static bool checkdistance = false;
	static bool checkbox = false;
	static bool checklsekeleton = false;
	static float slider = 0.f;
	static int currtab = 1;
	static bool corraRapidao = false;
	static int selected_ = 0;

	bool isMenuShow = *(bool*)0xB7CB49;



	if (!isMenuShow)
	{
		//render esp
		Espki->RenderEsp();
		Espki->RenderEspObjects();

		//Update Aiming
		pAiming->Update();

		// Update Aimbot
		pAiming->SmoothAimbot();

		//Macro
		pAutoPm->Update();

		ImGui::PushFont(SnowFont);
		pHud->RenderHud(pDevice);
		ImGui::PopFont();





		SetElegantTheme();

		if (pAiming->playerID != -1)
		{
			sampapi::CVector pos = {
				60.0,((float)GetSystemMetrics(1) / 2.f),0.0
			};
			ImGui::PushFont(SnowFont);
			std::string target = "{ff0000}Alvo {0dff00}" + std::string(sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetName(pAiming->playerID));
			Espki->RenderText(target.c_str(), pos.x, pos.y, IM_COL32(255, 255, 255, 255), 3.f);
			ImGui::PopFont();
		}


		if (condition)
		{


			static bool canClose = false;
			static bool yes = false;
			static bool activateAidropMacro = false;
			static const char* Combo_Items[] = { AY_OBFUSCATE("Head"),AY_OBFUSCATE("Virilha"),AY_OBFUSCATE("Pe")};

			ImGui::PushFont(font);
			ImGui::Begin(AY_OBFUSCATE("GTA SAMP BASIC MENU"), &canClose,
				ImGuiWindowFlags_NoResize |
				ImGuiWindowFlags_NoCollapse |
				ImGuiWindowFlags_NoSavedSettings |
				ImGuiWindowFlags_NoTitleBar);
			ImGui::SetWindowSize({ 1002,612 });

			ImGui::BeginChild(AY_OBFUSCATE("##titleBar"), { -1,50 });
			ImGui::Image(TitleLogo, { 262.f , 50.f});
			ImGui::SameLine(262.f+230.f);
			if(ImGui::Button(AY_OBFUSCATE("Save config")))
				pConfig->Save();
			ImGui::EndChild();
			ImGui::Image(Separator_ImgT, { 1002 , 12.f });

			ImGui::BeginChild(AY_OBFUSCATE("#kkframeone"),{160,-1});
			if (ImGui::Button(AY_OBFUSCATE("ASSISTENCIA DE MIRA"), { -1,50 })) currtab = 0;
			if (ImGui::Button(AY_OBFUSCATE("ESP VISUAL"), { -1,50 })) currtab = 1;
			if (ImGui::Button(AY_OBFUSCATE("PERSONAGEM"), { -1,50 }))  currtab = 2;
			if (ImGui::Button(AY_OBFUSCATE("DIVERSOS"), { -1,50 })) currtab = 3;
			if (ImGui::Button(AY_OBFUSCATE("HUD"), { -1,50 })) currtab = 4;
			if (ImGui::Button(AY_OBFUSCATE("CVR"), { -1,50 })) currtab = 5;
			if (ImGui::Button(AY_OBFUSCATE("CONFIG"), { -1,50 })) currtab = 6;
			ImGui::EndChild();

			ImGui::SameLine();

			ImGui::BeginChild(AY_OBFUSCATE("##mainframe"), { -1,-1 });
			if (currtab == 0)
			{
				ImGui::SliderFloat(AY_OBFUSCATE("FOV RADIUS"), &pConfig->Radius, 1.f, 1360.f, "%.2f");
				ImGui::SliderFloat(AY_OBFUSCATE("Precisao"), &pConfig->SilentAccuracy, 20.f, 100.f, "%.1f");
				ImGui::Checkbox(AY_OBFUSCATE("Object Mode"), &pConfig->Object_Mode);
				ImGui::Separator();
				ImGui::BeginChild(AY_OBFUSCATE("##aimbot"),{ 400,-1});

				ImGui::Text(AY_OBFUSCATE("AimBot"));
				ImGui::Separator();
				ImGui::Checkbox(AY_OBFUSCATE("AIMBOT"), &pConfig->ToggleAimBot);
				ImGui::Checkbox(AY_OBFUSCATE("LOCK ON (Faz o aimbot puxar sem suavidade)"), &pConfig->Lock_On);
				ImGui::Checkbox(AY_OBFUSCATE("TRAVAR EIXO Y"), &pConfig->ToggleLockY);
				ImGui::SliderFloat(AY_OBFUSCATE("Suavidade "), &pConfig->AimBotSmoothness, 1.0f, 100.f, "%.2f");
				ImGui::EndChild();
				ImGui::SameLine(0.f,8.f);

				ImGui::BeginChild(AY_OBFUSCATE("##silentaimbot"), {400,-1 });
				ImGui::Combo("Esqueleto", &selected_, Combo_Items, IM_ARRAYSIZE(Combo_Items));
				{
					switch (selected_)
					{
					case 0:
						pConfig->target_Bone = 8;
						break;
					case 1:
						pConfig->target_Bone = 51;
						break;
					case 2:
						pConfig->target_Bone = 54;
						break;
					default:
						pConfig->target_Bone = 8;
						break;
					}
				}

				ImGui::Text(AY_OBFUSCATE("Silent Aim"));
				ImGui::Separator();
				ImGui::Checkbox(AY_OBFUSCATE("SILENT AIM"), &pConfig->ToggleSilent);
				ImGui::Checkbox(AY_OBFUSCATE("IGNORE EVERYTHING"), &pConfig->IgnoreEverything);
				ImGui::Checkbox(AY_OBFUSCATE("NO RECOIL"), &pConfig->NoRecoil);
				ImGui::Text(AY_OBFUSCATE("FOV POSITION"));
				ImGui::Separator();
				ImGui::SliderFloat(AY_OBFUSCATE("FOV X"), &pConfig->AimX, 0.f, 360.f, "%.2f");
				ImGui::SliderFloat(AY_OBFUSCATE("FOV Y"), &pConfig->AimY, 0.f, 360.f, "%.2f");

				ImGui::EndChild();				
			}
			if (currtab == 1)
			{
				ImGui::Checkbox(AY_OBFUSCATE("IGNORAR AMIGOS"), &pConfig->IgnoreTeam);
				ImGui::Checkbox(AY_OBFUSCATE("ESP LINE"), &pConfig->ToggleLine);
				ImGui::Checkbox(AY_OBFUSCATE("ESP INFORMATIONS"), &pConfig->ToggleInformations);
				ImGui::Checkbox(AY_OBFUSCATE("ESP BOX"), &pConfig->ToggleBox);
				ImGui::SliderFloat(AY_OBFUSCATE("TRICKNESS"), &pConfig->trickness, 1.f, 50.f, "%.2f");
				ImGui::Text(AY_OBFUSCATE("Diversos"));
				ImGui::Separator();
				ImGui::Checkbox(AY_OBFUSCATE("ESP OBJECTS"), &pConfig->ToggshowleObjectPool);
				ImGui::Checkbox(AY_OBFUSCATE("ESP LABELS"), &pConfig->ToggshowleLabelPool);
			}
			if (currtab == 3)
			{
				ImGui::Text(AY_OBFUSCATE("Stats"));
				ImGui::Separator();
				ImGui::Checkbox(AY_OBFUSCATE("Max Stats"), &pConfig->max_Stats);
				ImGui::Text(AY_OBFUSCATE("Objkt"));
				ImGui::Separator();
				ImGui::Checkbox("Exploit Object edit", &pConfig->customObject);
				ImGui::InputInt("Obj id", &pConfig->obj_id);

			}
			if (currtab == 4)
			{
				ImGui::Text(AY_OBFUSCATE("Hud"));
				ImGui::Separator();
				ImGui::SliderFloat(AY_OBFUSCATE("Radar Largura"), &pConfig->RadarSize_X, 0.f, 450.f, "%.1f");
				ImGui::SliderFloat(AY_OBFUSCATE("Radar Altura"), &pConfig->RadarSize_Y, 0.f, 450.f, "%.1f");
				ImGui::SliderInt(AY_OBFUSCATE("Opacity"), &pConfig->Radar_Opacity, 0, 255, "%d");
				ImGui::SliderFloat(AY_OBFUSCATE("Radar X"), &pConfig->RadarX, 0.f, 1000.f, "%.1f");
				ImGui::SliderFloat(AY_OBFUSCATE("Radar Y"), &pConfig->RadarY, 0.f, 1000.f, "%.1f");
			}

			if (currtab == 5)
			{
				if (ImGui::Button(AY_OBFUSCATE("Reconnect")))
				{
					safeReconnect();
				}
			}


			if (currtab == 5)
			{
				if (ImGui::CollapsingHeader("Mini Macro Uber"))
				{
					ImGui::Text(AY_OBFUSCATE("Ultimo jogador a pedir uber [%d]"), pConfig->Uber_toId);
					ImGui::Separator();
					ImGui::Button("[+] -> Aceitar", { -1, 0 });
					ImGui::Button("[-] -> Deletar o id", { -1, 0 });
				}
				if (ImGui::CollapsingHeader("Mini Macro Auto Policial"))
				{
					ImGui::Checkbox("Ativar Auto PM", &pConfig->auto_pm);
				}
				if (ImGui::CollapsingHeader("Mini Macro Auto Paramedico"))
				{
					ImGui::Checkbox("Ativar Auto Paramedico", &pConfig->auto_paramedico);
				}

				if (ImGui::CollapsingHeader("Mini Macro Auto /abrir (airdrop)"))
				{
					ImGui::InputInt("Delay", &delay, 5);
					ImGui::Checkbox("Ativar", &activateAidropMacro);
				}
			}


			if (activateAidropMacro)
				sendCmdOpen();

			ImGui::PopFont();
			ImGui::EndChild();
			ImGui::End();
		}

		if (corraRapidao)
		{
			if (GetAsyncKeyState(VK_SPACE) & 0x8000)
			{
				correrRapidao();
			}
		}


		ImGui::EndFrame();
		ImGui::Render();

		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());

		if (GetAsyncKeyState(VK_MULTIPLY) & 0x8000)
		{
			sendCmdOpen();
		}
	}
}


void acceptCorridaUber(int action )
{
	static ULONGLONG last = 0;
	ULONGLONG now = GetTickCount64();

	if (pConfig->Uber_toId != -1)
	{
		if (now - last >= 800)
		{
			if (action == 0)
			{
				std::string cmd;
				cmd = "/aceitarcorrida " + std::to_string(pConfig->Uber_toId);
				sampapi::v037r5::RefInputBox()->Send(cmd.c_str());
			}
			else if (action == 1)
				pConfig->Uber_toId = -1;

			last = now;
		}
	}
}

void correrRapidao()
{
	static ULONGLONG last = 0;
	ULONGLONG now = GetTickCount64();
	if (pConfig->Uber_toId != -1)
	{
		if (now - last >= 20)
		{
			INPUT inputs[2] = {};
			inputs[0].type = INPUT_KEYBOARD;
			inputs[0].ki.wVk = VK_SPACE;
			inputs[1].type = INPUT_KEYBOARD;
			inputs[1].ki.wVk = VK_SPACE;
			inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
			SendInput(2, inputs, sizeof(INPUT));
			last = now;
		}
	}
}

void sendCmdOpen()
{
	static ULONGLONG last = 0;
	ULONGLONG now = GetTickCount64();
	if (now - last >= delay)
	{
		last = now;
		sampapi::v037r5::RefInputBox()->Send("/abrir");
	}
}

void updateCanDraw()
{
	static ULONGLONG last = 0;
	ULONGLONG now = GetTickCount64();
	if (now - last >= 870)
	{
		pConfig->canDraw = true;
	}
}


void spawnEach200()
{
	static ULONGLONG last = 0;
	ULONGLONG now = GetTickCount64();
	if (now - last >= 564)
	{
	}
}

void safeReconnect(int ms)
{
	static ULONGLONG last = 0;
	ULONGLONG now = GetTickCount64();

	auto netGame = sampapi::v037r5::RefNetGame();
	if (now - last >= ms)
	{
		netGame->SetState(sampapi::v037r5::CNetGame::GAME_MODE_WAITCONNECT);
		netGame->ShutdownForRestart();
		last = now;
	}
}

