#include "CEsp.h"
#include <memory>


//A58F0 ;; HOOK ADD BULLET //  SAMP  R5

Esp::CEsp* Espki;



Esp::CEsp::CEsp(LPDIRECT3DDEVICE9 d)
	: m_pDevice(d)
{
	sampapi::v037r5::RefInputBox()->AddCommand("idinspesor", &Espki->Command);
	sampapi::v037r5::RefInputBox()->AddCommand("idinspesoroff", &Espki->Command2);
	sampapi::v037r5::RefInputBox()->AddCommand("crush", &Espki->Command3);
}

void Esp::CEsp::RenderEsp()
{
	CTheScripts::bDisplayHud = false;


	sampapi::v037r5::CPlayerPool* PlayerPool = sampapi::v037r5::RefNetGame()->GetPlayerPool();
	if (PlayerPool != nullptr)
	{
		for (int i = 0; i < sampapi::v037r5::CPlayerPool::MAX_PLAYERS; i++)
		{
			if (PlayerPool->GetPlayer(i) != nullptr)
			{
				sampapi::v037r5::CPed* ped = PlayerPool->GetPlayer(i)->m_pPed;
				if (ped != nullptr)
				{

					const char* pName = PlayerPool->GetName(i);

					sampapi::CVector PlayerPosition_Head = {};
					sampapi::CVector PlayerPosition_FootLEFT = {};
					sampapi::CVector PlayerPosition_FootRIGHT = {};

					sampapi::CVector PlayerPosition_HeadLEFT = {};
					sampapi::CVector PlayerPosition_HeadRIGHT = {};

					ped->GetBonePosition(BONE::BONE_HEAD, &PlayerPosition_Head);
					ped->GetBonePosition(BONE::BONE_LEFTFOOT, &PlayerPosition_FootLEFT);
					ped->GetBonePosition(BONE::BONE_RIGHTFOOT, &PlayerPosition_FootRIGHT);

					ped->GetBonePosition(BONE::BONE_HEAD1, &PlayerPosition_HeadLEFT);
					ped->GetBonePosition(BONE::BONE_HEAD2, &PlayerPosition_HeadRIGHT);

					sampapi::CVector Middle_foot = {
						(PlayerPosition_FootLEFT.x + PlayerPosition_FootRIGHT.x) / 2.f ,
						(PlayerPosition_FootLEFT.y + PlayerPosition_FootRIGHT.y) / 2.f ,
						((PlayerPosition_FootLEFT.z - 0.2f) + (PlayerPosition_FootRIGHT.z - 0.2f)) / 2.f
					};

					sampapi::CVector Middle_Brain = {
						(PlayerPosition_HeadLEFT.x + PlayerPosition_HeadRIGHT.x) / 2.f ,
						(PlayerPosition_HeadLEFT.y + PlayerPosition_HeadRIGHT.y) / 2.f ,
						((PlayerPosition_HeadLEFT.z + 0.3f) + (PlayerPosition_HeadRIGHT.z + 0.3f)) / 2.f
					};


					sampapi::CVector LocalPosition_Head = {};
					sampapi::CVector LocalPosition_Foot = {};

					auto LocalPlayerPed = PlayerPool->GetLocalPlayer()->m_pPed;



					LocalPlayerPed->GetBonePosition(BONE::BONE_HEAD, &LocalPosition_Head);
					LocalPlayerPed->GetBonePosition(BONE::BONE_LEFTFOOT, &LocalPosition_Foot);

		
					sampapi::CVector ScrenPos[3] = {};

					bool amigo = PlayerPool->GetLocalPlayer()->GetColorAsARGB() != PlayerPool->GetPlayer(i)->GetColorAsARGB();
					if (pConfig->IgnoreTeam && !amigo) continue;
					
		
					
					gamesa::W2S_2(LocalPosition_Head, ScrenPos[1]);
					gamesa::W2S_2(Middle_Brain, ScrenPos[2]);
					if (!gamesa::W2S_2(Middle_foot, ScrenPos[0]))continue;

			

					

					if (pConfig->ToggleLine)
						drawLine(ImVec2(ScrenPos[0].x,ScrenPos[0].y), ImVec2((float)GetSystemMetrics(0) / 2.f,(float)GetSystemMetrics(1)), 2.f, 0.f,this->PlayerColorGet(PlayerPool->GetPlayer(i)->GetColorAsRGBA()));

			
					

					if (pConfig->ToggleInformations)
					{
						sampapi::v037r5::RefNetGame()->m_pSettings->m_fNameTagsDrawDist = FLT_MAX;


						char fFormat[256];
						sprintf(fFormat, "%s | %s | %s | Distance %.0f ", pName, getWeaponName(ped->GetCurrentWeaponSlot()->m_eWeaponType),
							amigo ? "Inimigo" : "Amigao", ped->GetDistanceToLocalPlayer());

						//this->DrawSampNameTags(ImVec2(ScrenPos[2].x, ScrenPos[2].y), fFormat, IM_COL32_WHITE, 1.f, 1.f, 1.f);

						ImVec2 calc = ImGui::CalcTextSize(fFormat);
						ImVec2 pos(ScrenPos[0].x - calc.x / 2.f, ScrenPos[0].y + 7.f);
						RenderOverlayText(pos, this->PlayerColorGet(PlayerPool->GetPlayer(i)->GetColorAsRGBA()), true, fFormat, (const char*)0);
					}

					if (pConfig->ToggleBox)
					{
						float boxHeight = fabsf(ScrenPos[2].y - ScrenPos[0].y);

						Vector3 TL_v = { ScrenPos[2].x - (boxHeight / 4),(ScrenPos[2].y),0.f };
						Vector3 TR_v = { ScrenPos[2].x + (boxHeight / 4),(ScrenPos[2].y),0.f };
						Vector3 BL_v = { ScrenPos[0].x - (boxHeight / 4),(ScrenPos[0].y),0.f };
						Vector3 BR_v = { ScrenPos[0].x + (boxHeight / 4),(ScrenPos[0].y),0.f };

						drawLine(ImVec2(TL_v.x, TL_v.y), ImVec2(TR_v.x, TR_v.y), pConfig->trickness, 0.f, this->PlayerColorGet(PlayerPool->GetPlayer(i)->GetColorAsRGBA()));
						drawLine(ImVec2(BL_v.x, BL_v.y), ImVec2(BR_v.x, BR_v.y), pConfig->trickness, 0.f, this->PlayerColorGet(PlayerPool->GetPlayer(i)->GetColorAsRGBA()));
						drawLine(ImVec2(BL_v.x, BL_v.y), ImVec2(TL_v.x, TL_v.y), pConfig->trickness, 0.f, this->PlayerColorGet(PlayerPool->GetPlayer(i)->GetColorAsRGBA()));
						drawLine(ImVec2(BR_v.x, BR_v.y), ImVec2(TR_v.x, TR_v.y), pConfig->trickness, 0.f, this->PlayerColorGet(PlayerPool->GetPlayer(i)->GetColorAsRGBA()));
					}
				}
			}
		}
	}
}


std::vector<int> Allowed = {
19341,19343,19344,19345,19342,
19054,19055,19056,19057,1550,
18880,18849,19527,19194,11731,
11732,1240,19320,19528,11704,
1583,1584,19058,19056,19057,
19941,2784,19617,1274
};


void Esp::CEsp::RenderEspObjects()
{
	auto pool = sampapi::v037r5::RefNetGame()->GetObjectPool();
	auto labelPool = sampapi::v037r5::RefNetGame()->m_pPools->m_pLabel;
	auto pickuppool = sampapi::v037r5::RefNetGame()->GetPickupPool();



	if (pConfig->ToggshowleLabelPool)
	{
		for (int i = 0; i < 2048; i++)
		{
			if (labelPool->m_bNotEmpty[i])
			{
				sampapi::CVector out;
				auto pos = labelPool->m_object[i].m_position;
				if (gamesa::W2S_2(pos, out))
				{
					RenderText(labelPool->m_object[i].m_pText, out.x, out.y, labelPool->m_object[i].m_color);
				}
			}
		}
	}



	if (pConfig->ToggshowleObjectPool)
	{
		for (int i = 0; i < sampapi::v037r5::CObjectPool::MAX_OBJECTS; i++)
		{
			if (pool != nullptr)
			{
				if (pool->Get(i) != nullptr)
				{
					sampapi::CMatrix mat;
					sampapi::CVector output;
					pool->Get(i)->GetMatrix(&mat);

					if (gamesa::W2S_2(mat.pos, output))
					{
						if (std::find(Allowed.begin(), Allowed.end(), pool->Get(i)->m_nModel) != Allowed.end())
						{
							std::string formatt;
							formatt = " Model: " + std::to_string(pool->Get(i)->m_nModel);

							drawLine(ImVec2(output.x, output.y), ImVec2((float)GetSystemMetrics(0) / 2.f, (float)GetSystemMetrics(1)), pConfig->trickness, 0.f, IM_COL32(255, 255, 255, 255));

							DrawNameTag(output, (char*)formatt.c_str());
						}
					}
				}
			}
		}
	}

	for (size_t i = 0; i < sampapi::v037r5::CPickupPool::MAX_PICKUPS; i++)
	{
		if (pickuppool != nullptr)
		{
			if (pickuppool->m_object[i].m_nModel == 1274)
			{
				auto obj = pickuppool->m_object[i];
				sampapi::CVector output;
				if (gamesa::W2S_2(obj.m_position, output))
				{
					std::string target = "{ff0000}TESOURO {0dff00} ECONTRADO!";
					drawLine(ImVec2(output.x, output.y), ImVec2((float)GetSystemMetrics(0) / 2.f, (float)GetSystemMetrics(1)), pConfig->trickness, 0.f, IM_COL32(255, 255, 255, 255));
					Espki->RenderText(target.c_str(), output.x, output.y, IM_COL32(255, 255, 255, 255), 3.f);
				}
			}
		}
	}
}

void Esp::CEsp::RenderOverlayText(ImVec2& posCur, ImU32 col, bool bOutline, const char* text_begin, const char* text_end,float outline)
{
	float ioutline = outline;
	if (bOutline)
	{
		posCur.x -= ioutline;
		ImGui::GetForegroundDrawList()->AddText(posCur, ImColor(IM_COL32_BLACK), text_begin, text_end);
		posCur.x += ioutline;
		// right
		posCur.x += ioutline;
		ImGui::GetForegroundDrawList()->AddText(posCur, ImColor(IM_COL32_BLACK), text_begin, text_end);
		posCur.x -= ioutline;
		// above
		posCur.y -= ioutline;
		ImGui::GetForegroundDrawList()->AddText(posCur, ImColor(IM_COL32_BLACK), text_begin, text_end);
		posCur.y += ioutline;
		// below
		posCur.y += ioutline;
		ImGui::GetForegroundDrawList()->AddText(posCur, ImColor(IM_COL32_BLACK), text_begin, text_end);
		posCur.y -= ioutline;
	}
	ImGui::GetForegroundDrawList()->AddText(posCur, col, text_begin, text_end);
}

void Esp::CEsp::drawBox(sampapi::CVector head, sampapi::CVector foot)
{
}

void Esp::CEsp::drawLine(const ImVec2 &point1, const ImVec2& point2,
	float trickness, float stroke, ImU32 col)
{
	ImGui::GetForegroundDrawList()->AddLine(point1, point2, col, pConfig->trickness);

	//draw_d3d_line(point1.x - 1, point1.y -1, point2.x -1, point2.y-1, stroke * pConfig->trickness, true,D3DCOLOR_ARGB(255,0,0,0));
	//draw_d3d_line(point1.x + 1, point1.y + 1, point2.x + 1, point2.y + 1, stroke * pConfig->trickness, true, D3DCOLOR_ARGB(255, 0, 0, 0));
	//draw_d3d_line(point1.x, point1.y, point2.x, point2.y,  pConfig->trickness, true, color);

	//ImGui::GetForegroundDrawList()->AddLine({ point1.x - 1,point1.y - 1 }, { point2.x - 1,point2.y - 1 }, IM_COL32(0, 0, 0, 255), stroke * pConfig->trickness);
	//ImGui::GetForegroundDrawList()->AddLine({ point1.x + 1,point1.y + 1 }, { point2.x + 1,point2.y + 1 }, IM_COL32(0, 0, 0, 255), stroke * pConfig->trickness);
	//ImGui::GetForegroundDrawList()->AddLine({ point1.x,point1.y }, { point2.x,point2.y }, color, pConfig->trickness);
}

void Esp::CEsp::draw_d3d_line(float x1, float y1, float x2, float y2, float width, bool antialias, DWORD color)
{
	ID3DXLine* line;
	D3DXCreateLine(m_pDevice, &line);
	D3DXVECTOR2 vecLine[] ={D3DXVECTOR2{x1,y1},D3DXVECTOR2{x2,y2}};
	line->SetWidth(width);
	line->SetAntialias(antialias);
	line->Begin();
	line->Draw(vecLine, 2, color);
	line->End();
	line->Release();
}

void Esp::CEsp::DrawSampNameTags(const ImVec2& pos, char* szName, ImU32 col, float fDist, float fHealth, float fArmour)
{
	ImVec2 screen(ImGui::GetIO().DisplaySize.x / 2.f, ImGui::GetIO().DisplaySize.y / 2.f);
	ImVec2 scale(ImGui::GetIO().DisplaySize.x * screen.x, ImGui::GetIO().DisplaySize.y * screen.y);

	//Color
	static const ImU32 HealthBarColor = ImColor(0xB9, 0x22, 0x28, 0xFF);
	static const ImU32 HealthBarBGColor = ImColor(0x4B, 0x0B, 0x14, 0xFF);
	


	ImVec2 outPos;
	outPos.x = pos.x;
	outPos.y = pos.y;
	outPos.x -= ImGui::CalcTextSize(szName).x /2.f;
	this->RenderOverlayText(outPos, col, true, szName,"");



	if (fHealth < 0.0f) return;





}


void Esp::CEsp::DrawNameTag(sampapi::CVector head, char* name)
{
	ImGui::GetForegroundDrawList()->AddText({ head.x + 1,head.y + 1 }, IM_COL32(0, 0, 0, 255), name);
	ImGui::GetForegroundDrawList()->AddText({ head.x - 1,head.y - 1 }, IM_COL32(0, 0, 0, 255), name);
	ImGui::GetForegroundDrawList()->AddText({ head.x,head.y}, IM_COL32(255, 255, 255, 255), name);
}

/*bool __stdcall Esp::CEsp::hkFireInstantHit(void* this_, CEntity* pFiringEntity, CVector* pOrigin, CVector* pMuzzle, CEntity* pTargetEntity, CVector* pTarget, CVector* pVec, bool bCrossHairGun, bool bCreateGunFx)
{
	return Espki->oFireInstantHit( this_, pFiringEntity,  pOrigin, pMuzzle,  pTargetEntity,  pTarget,  pVec,  bCrossHairGun,  bCreateGunFx);
}*/

void Esp::CEsp::setEspMode(int mode)
{

}

const char* Esp::CEsp::getWeaponName(unsigned int id)
{
	switch (id)
	{
	case WEAPONTYPE_UNARMED:return "UNARMED";
	case WEAPONTYPE_BRASSKNUCKLE:return "M4";
	case WEAPONTYPE_GOLFCLUB:return "GOLF CLUB";
	case WEAPONTYPE_NIGHTSTICK:return "NIGHT STICK";
	case WEAPONTYPE_KNIFE:return "KNIFE";
	case WEAPONTYPE_BASEBALLBAT:return "BASEBALL BAT";
	case WEAPONTYPE_SHOVEL:return "SHOVEL";
	case WEAPONTYPE_POOLCUE:return "POOL CLUB";
	case WEAPONTYPE_KATANA:return "KATANA";
	case WEAPONTYPE_CHAINSAW:return "CHAINSAW";
	case WEAPONTYPE_DILDO1:return "DILDO1";
	case WEAPONTYPE_DILDO2:return "DILDO2";
	case WEAPONTYPE_VIBE1:return "VIBE1";
	case WEAPONTYPE_VIBE2:return "VIBE2";
	case WEAPONTYPE_FLOWERS:return "FLOWERS";
	case WEAPONTYPE_CANE:return "CANO";
	case WEAPONTYPE_GRENADE:return "GRANADA";
	case WEAPONTYPE_TEARGAS:return "TEAR GAS";
	case WEAPONTYPE_MOLOTOV:return "MOTOLOV";
	case WEAPONTYPE_ROCKET:return "ROCKET";
	case WEAPONTYPE_ROCKET_HS:return "ROCKET HS";
	case WEAPONTYPE_FREEFALL_BOMB:return "FREEFALL BOMB";
	case WEAPONTYPE_PISTOL:return "PISTOL";
	case WEAPONTYPE_PISTOL_SILENCED:return "PISTOLA SILENCED";
	case WEAPONTYPE_DESERT_EAGLE:return "DESET EAGLE";
	case WEAPONTYPE_SHOTGUN:return "SHOTGUN";
	case WEAPONTYPE_SAWNOFF:return "SAWN OFF";
	case WEAPONTYPE_SPAS12:return "SPAS 12";
	case WEAPONTYPE_MICRO_UZI:return "MICRO UZI";
	case WEAPONTYPE_MP5:return "MP5";
	case WEAPONTYPE_AK47:return "AK-47";
	case WEAPONTYPE_M4:return "M4";
	case WEAPONTYPE_TEC9:return "TEC-9";
	case WEAPONTYPE_COUNTRYRIFLE:return "COUNTRY RIFLE";
	case WEAPONTYPE_SNIPERRIFLE:return "SNIPER RIFLE";
	case WEAPONTYPE_RLAUNCHER:return "R LAUNCHER";
	case WEAPONTYPE_RLAUNCHER_HS:return "R LAUNCHER HS";
	case WEAPONTYPE_MINIGUN:return "MINIGUN";
	}
	return nullptr;
}
