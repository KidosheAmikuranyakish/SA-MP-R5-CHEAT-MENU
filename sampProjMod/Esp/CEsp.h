#pragma once
#include "../game/sampinclude.h"
#include "../menuvariables.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_internal.h"
#include "../game/memorysa.hpp"
#include <plugin.h>
#include <common.h>
#include <CPed.h>
#include <CWorld.h>
#include <CGame.h>
#include <CWeapon.h>
#include <d3d9.h>
#include <d3dx9.h>
#include "../include/detours.h"
#include "../Config/Config.h"
#include "../Raknet/RakClient.h"
#include "../Raknet/BitStream.h"
#include <game_sa/CTheScripts.h>



//typedef bool(__stdcall* tFireInstantHit)(void*, CEntity*, CVector*, CVector*, CEntity*, CVector*, CVector*, bool, bool);//
//oFireInstantHit = reinterpret_cast<tFireInstantHit>((uintptr_t)GetModuleHandleA("samp.dll") + 0xB64E0);


namespace Esp
{
	class CEsp
	{
	public:

		CEsp(LPDIRECT3DDEVICE9 d);
		~CEsp(){}

		void RenderEsp();
		void RenderEspObjects();
		void RenderOverlayText(ImVec2& posCur, ImU32 col, bool bOutline, const char* text_begin, const char* text_end, float outline = 2.f);
		void setEspMode(int mode);
		void drawBox(sampapi::CVector head, sampapi::CVector foot);
		void drawLine(const ImVec2& point1, const ImVec2& point2,
			float trickness, float stroke, ImU32 col);
		void draw_d3d_line(float x1, float y1, float x2, float y2, float width, bool antialias, DWORD color);

		void DrawSampNameTags(const ImVec2& pos, char* szName, ImU32 col, float fDist, float fHealth, float fArmour);

		void DrawNameTag(sampapi::CVector head, char* name);
		enum mode
		{
			top = 0,
			bottom = 1,
			center = 2
		};



		bool ProcessInlineHexColor(const char* start, const char* end, ImVec4& color)
		{
			const int hexCount = (int)(end - start);
			if (hexCount == 6 || hexCount == 8)
			{
				char hex[9];
				strncpy(hex, start, hexCount);
				hex[hexCount] = 0;

				unsigned int hexColor = 0;
				if (std::sscanf(hex, "%x", &hexColor) > 0)
				{
					color.x = static_cast<float>((hexColor & 0x00FF0000) >> 16) / 255.0f;
					color.y = static_cast<float>((hexColor & 0x0000FF00) >> 8) / 255.0f;
					color.z = static_cast<float>((hexColor & 0x000000FF)) / 255.0f; 
					color.w = 1.0f;

					if (hexCount == 8)
						color.w = static_cast<float>((hexColor & 0xFF000000) >> 24) / 255.0f;

					return true;
				}
			}


			return false;
		}


		void RenderText(const char* u8Str, float posX, float posY, uint32_t dwColor,float outline = 2.f)
		{
			std::string text(u8Str);
			ImVec2 posCur(posX, posY);
			ImColor colorCur(dwColor);
			ImVec4 col;

			size_t start = 0;

			while (start < text.size())
			{
				size_t hexOpen = text.find('{', start);
				size_t hexClose = (hexOpen != std::string::npos ? text.find('}', hexOpen) : std::string::npos);


				if (hexOpen == std::string::npos || hexClose == std::string::npos)
				{
					std::string remaining = text.substr(start);

					size_t lineStart = 0;
					size_t lineEnd;

					while ((lineEnd = remaining.find('\n', lineStart)) != std::string::npos)
					{

						this->RenderOverlayText(posCur, colorCur, true,
							remaining.c_str() + lineStart,
							remaining.c_str() + lineEnd, outline);

						posCur.y += ImGui::GetTextLineHeight();
						posCur.x = posX; 
						lineStart = lineEnd + 1;
					}

	
					this->RenderOverlayText(posCur, colorCur, true,
						remaining.c_str() + lineStart,
						remaining.c_str() + remaining.size(), outline);

					return;
				}

	
				if (hexOpen > start)
				{
					std::string block = text.substr(start, hexOpen - start);

					size_t lineStart = 0;
					size_t lineEnd;

					while ((lineEnd = block.find('\n', lineStart)) != std::string::npos)
					{
						this->RenderOverlayText(posCur, colorCur, true,
							block.c_str() + lineStart,
							block.c_str() + lineEnd, outline);

						posCur.y += ImGui::GetTextLineHeight();
						posCur.x = posX; 
						lineStart = lineEnd + 1;
					}


					this->RenderOverlayText(posCur, colorCur, true,
						block.c_str() + lineStart,
						block.c_str() + block.size(), outline);

					posCur.x += ImGui::CalcTextSize(block.c_str() + lineStart,
						block.c_str() + block.size()).x;
				}


				if (hexClose - hexOpen == 7 &&
					ProcessInlineHexColor(text.c_str() + hexOpen + 1,
						text.c_str() + hexClose,
						col))
				{
					colorCur = col;
				}

				start = hexClose + 1;
			}
		}




	private:
		LPDIRECT3DDEVICE9 m_pDevice;


		static void __cdecl Command(const char* params) {
			std::string string_params = params;
			std::istringstream iss(string_params);
			std::vector <std::string> tokens;
			std::string currtoken;
			while (iss >> currtoken)
			{
				tokens.push_back(currtoken);
			}

			if (tokens.size() >= 1)
			{

				pConfig->Id_Reconnect = std::stoi(tokens[0]);
				std::string output = "| ID-INSPESOR | Ativado. Irei reconectar para você toda vez que o id " + std::to_string(pConfig->Id_Reconnect) + " se desconectar.";
				sampapi::v037r5::RefChat()->AddMessage(D3DCOLOR_RGBA(255, 0, 0, 255), output.c_str());
			}
			else
				sampapi::v037r5::RefChat()->AddMessage(D3DCOLOR_RGBA(0, 223, 0, 255), "| ID-INSPESOR | /idinspesor <id>");
		}

		static void __cdecl Command2(const char* params)
		{

			pConfig->Id_Reconnect = -1;
			sampapi::v037r5::RefChat()->AddMessage(D3DCOLOR_RGBA(0, 223, 0, 255), "| ID-INSPESOR | Desabilitado.");
		}

		static void __cdecl Command3(const char* params)
		{
			std::string string_params = params;
			std::istringstream iss(string_params);
			std::vector <std::string> tokens;
			std::string currtoken;
			while (iss >> currtoken)
			{
				tokens.push_back(currtoken);
			}

			if (tokens.size() >= 1)
			{
				int vehid = std::stoi(tokens[0]);
				auto vehicle = sampapi::v037r5::RefNetGame()->GetVehiclePool()->Get(vehid);
				if (vehicle)
				{
					BitStream bs;
					sampapi::v037r5::Synchronization::UnoccupiedData deita;
					sampapi::CMatrix mat;
					vehicle->GetMatrix(&mat);

					int packet_ = PacketEnumeration::ID_UNOCCUPIED_SYNC;
					sampapi::CVector roll(0e+1000, 0e+1000, 0e+1000);


					deita.m_nVehicleId = std::stoi(tokens[0]);
					deita.m_roll = roll;
					deita.m_position = mat.pos;
					deita.m_nSeatId = 3;
		


					bs.Write((uint8_t)packet_);
					bs.Write((char*)&deita, sizeof(deita));

					sampapi::v037r5::RefNetGame()->GetRakClient()->Send(&bs, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, (char)0);
				}
				else
					sampapi::v037r5::RefChat()->AddMessage(D3DCOLOR_RGBA(0, 223, 0, 255), "| crush | Veículo fornecido é inválido ;(");
			}
			else
				sampapi::v037r5::RefChat()->AddMessage(D3DCOLOR_RGBA(0, 223, 0, 255), "| crush | /crush <car-id>");
		}

		const char* getWeaponName(unsigned int id);
		struct RGBA
		{
			float r;
			float g;
			float b;
			float a;
		};

		DWORD PlayerColorGet(D3DCOLOR Color)
		{
			return static_cast<DWORD>(D3DCOLOR_RGBA(Color >> 8, Color >> 16, Color >> 24, 255));
		}
	};
};

extern Esp::CEsp* Espki;