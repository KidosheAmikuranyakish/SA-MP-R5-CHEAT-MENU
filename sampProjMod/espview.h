#pragma once
#include "game/memorysa.hpp"
#include "maths/maths.h"
#include "imgui/imgui.h"
#include "game/sampinclude.h"

enum ESPLINE
{
	TO_TOP     = 0,
	TO_BOTTOM  = 1,
	TO_MYPED   = 2,
};

typedef struct
{
	bool toggleLine;
	bool toggleBox;
	bool toggleDist;
	bool toggleSkeleton;
	int linePosition;
	float espfov;
}espconfig;

// colors
ImU32 redColor = IM_COL32(255, 0, 0, 255);
ImU32 greenColor = IM_COL32(0, 255, 0, 255);
ImU32 blueColor = IM_COL32(0, 0, 255, 255);
ImU32 unknowncolor = IM_COL32(25, 12, 54, 255);




inline void ESPRENDER(espconfig & espcfg)
{
	
	//enemy position
	Vector3 enemyposition{ 0.f, 0.f, 0.f };
	Vector3 enemyscreen{ 0.f, 0.f, 0.f };

	//my position
	Vector3 myposition{ 0.f, 0.f,0.f };
	Vector3 myscreen{ 0.f, 0.f, 0.f };

	// skeleton positions

	//Olho Direito
	Vector3 BONE_HEAD1_v{ 0.f, 0.f, 0.f };

	//Olho Esquerdo
	Vector3 BONE_HEAD2_v{ 0.f, 0.f, 0.f };


	//base 
	Vector3 BONE_ROOT_v{ 0.f, 0.f,0.f }; // ID 0

	//tronco
	Vector3 BONE_UPPERTORSO_v{ 0.f, 0.f,0.f }; // ID 4

	//ombro direito
	Vector3 BONE_RIGHTSHOULDER_v{ 0.f, 0.f,0.f }; // ID 22

	//ombro esquerdo
	Vector3 BONE_LEFTSHOULDER_v{ 0.f, 0.f,0.f }; // ID 32
	
	//cotovelo direito
	Vector3 BONE_RIGHTELBOW_v{ 0.f,0.f ,0.f }; // ID 23

	//cotovelo esquerdo
	Vector3 BONE_LEFTELBOW_v{ 0.f,0.f ,0.f }; // ID 33

	//pulso direito
	Vector3 BONE_RIGHTWRIST_v{ 0.f,0.f ,0.f }; // ID 24

	//pulso esquerdo
	Vector3 BONE_LEFTWRIST_v{ 0.f,0.f ,0.f }; // ID 34

	//quadril direito
	Vector3  BONE_RIGHTHIP_v{ 0.f,0.f,0.f }; // ID 51

	//quadril esquerdo
	Vector3  BONE_LEFTHIP_v{ 0.f,0.f,0.f }; // ID 41

	//joelho direito
	Vector3  BONE_RIGHTKNEE_v{ 0.f,0.f,0.f }; // ID 52

	//joelho esquerdo
	Vector3  BONE_LEFTKNEE_v{ 0.f,0.f,0.f }; // ID 42

	//tornozelo direito
	Vector3  BONE_RIGHTANKLE_v{ 0.f,0.f,0.f }; // ID 53

	//tornozelo esquerdo
	Vector3  BONE_LEFTANKLE_v{ 0.f,0.f,0.f }; // ID 43

	//pé direito
	Vector3 BONE_RIGHTFOOT_v{ 0.f,0.f,0.f }; //  cansei

	//pé esquerdo
	Vector3 BONE_LEFTFOOT_v{ 0.f,0.f,0.f }; // cansei de dizer o ID







	float printpos{ 0.f };
	char buffer[230];

	for (int i = 1; i < 140; i++)
	{
		myposition    = gamesa::getPlayerPositionByID(0);
		enemyposition = gamesa::getPlayerPositionByID(i);


		if (enemyposition.x > 0.f ||
			enemyposition.y > 0.f ||
			enemyposition.z > 0.f)
		{
			//HEAD
			if (!gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_HEAD), enemyscreen))
				continue;

			Vector3 HeadPos1 = gamesa::getPedBonePositionByID(i, BONE::BONE_HEAD1);
			Vector3 HeadPos2 = gamesa::getPedBonePositionByID(i, BONE::BONE_HEAD2);
			Vector3 FeetPos1 = gamesa::getPedBonePositionByID(i, BONE::BONE_LEFTFOOT);
			Vector3 FeetPos2 = gamesa::getPedBonePositionByID(i, BONE::BONE_RIGHTFOOT);

			//get center beetwen LEFT feet and RIGHT feet
			Vector3 middleFoot{
				(FeetPos1.x + FeetPos2.x) / 2.f,
				(FeetPos1.y + FeetPos2.y) / 2.f,
				(FeetPos1.z + FeetPos2.z) / 2.f,
			};
			Vector3 middleBrain{
			(HeadPos1.x + HeadPos2.x) / 2.f,
			(HeadPos1.y + HeadPos2.y) / 2.f,
			((HeadPos1.z + 0.1f) + (HeadPos2.z + 0.1f)) / 2.f };

		


			gamesa::W2S(myposition, myscreen);


			sprintf_s(buffer, "dist: %.1f",maths::DistanceToPoint(enemyposition,myscreen));


			//is ESP LINE toggled
			if (espcfg.toggleLine)
			{


				Vector3 scrMiddleBrain{ 0 };

				Vector3 scrmiddleFoot{ 0 };



				if (!gamesa::W2S(middleBrain, scrMiddleBrain))
					continue;

				if (!gamesa::W2S(middleFoot, scrmiddleFoot))
					continue;

				if (espcfg.linePosition == ESPLINE::TO_MYPED)
				{
					ImGui::GetForegroundDrawList()->AddCircle({ myscreen.x,myscreen.y }, 3.f, blueColor, 6.f, 3.5);
					ImGui::GetForegroundDrawList()->AddLine({ myscreen.x,myscreen.y }, { scrmiddleFoot.x,scrmiddleFoot.y }, redColor, 2.f);
					//ImGui::GetForegroundDrawList()->AddCircle({ scrmiddleFoot.x,scrmiddleFoot.y }, 3.f, greenColor, 6.f, 3.5);
				}
				else if (espcfg.linePosition == ESPLINE::TO_TOP)
				{
					ImGui::GetForegroundDrawList()->AddCircle({ (float)GetSystemMetrics(0) / 2,0 }, 3.f, blueColor, 6.f, 3.5);
					ImGui::GetForegroundDrawList()->AddLine({(float)GetSystemMetrics(0) / 2,0}, { scrMiddleBrain.x,scrMiddleBrain.y}, redColor, 2.f);
					//ImGui::GetForegroundDrawList()->AddCircle({ scrMiddleBrain.x,scrMiddleBrain.y }, 3.f, greenColor, 6.f, 3.5);
				}
				else if (espcfg.linePosition == ESPLINE::TO_BOTTOM)
				{
					ImGui::GetForegroundDrawList()->AddCircle({ (float)GetSystemMetrics(0), (float)GetSystemMetrics(1)}, 3.f, blueColor, 6.f, 3.5);
					ImGui::GetForegroundDrawList()->AddLine({ (float)GetSystemMetrics(0) / 2, (float)GetSystemMetrics(1)}, { scrmiddleFoot.x,scrmiddleFoot.y }, redColor, 2.f);
					//ImGui::GetForegroundDrawList()->AddCircle({ scrmiddleFoot.x,scrmiddleFoot.y }, 3.f, greenColor, 6.f, 3.5);
				}
			}

			

			//is ESP DISTANCE toggled
			if (espcfg.toggleDist)
				ImGui::GetBackgroundDrawList()->AddText({ enemyscreen.x,enemyscreen.y }, redColor, buffer);

			if (espcfg.toggleBox)
			{

				Vector3 scrMiddleBrain{ 0 };
				Vector3 scrmiddleFoot{ 0 };


				if (!gamesa::W2S(middleBrain, scrMiddleBrain))
					continue;

				if (!gamesa::W2S(middleFoot, scrmiddleFoot))
					continue;


				float boxHeight = fabsf(scrMiddleBrain.y - scrmiddleFoot.y);

				Vector3 TL_v = { scrMiddleBrain.x - (boxHeight / 4),scrMiddleBrain.y,0.f };
				Vector3 TR_v = { scrMiddleBrain.x + (boxHeight / 4),scrMiddleBrain.y,0.f };
				Vector3 BL_v = { scrmiddleFoot.x - (boxHeight / 4),scrmiddleFoot.y,0.f };
				Vector3 BR_v = { scrmiddleFoot.x + (boxHeight / 4),scrmiddleFoot.y,0.f };


				ImGui::GetBackgroundDrawList()->AddLine({ TL_v.x,TL_v.y }, { TR_v.x,TR_v.y }, redColor, 2.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BL_v.x,BL_v.y }, { BR_v.x,BR_v.y }, redColor, 2.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BL_v.x,BL_v.y }, { TL_v.x,TL_v.y }, redColor, 2.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BR_v.x,BR_v.y }, { TR_v.x,TR_v.y }, redColor, 2.f);
			}


			if (espcfg.toggleSkeleton)
			{

				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_UPPERTORSO), BONE_UPPERTORSO_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_RIGHTSHOULDER), BONE_RIGHTSHOULDER_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_LEFTSHOULDER), BONE_LEFTSHOULDER_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_RIGHTELBOW), BONE_RIGHTELBOW_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_LEFTELBOW), BONE_LEFTELBOW_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_RIGHTWRIST), BONE_RIGHTWRIST_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_LEFTWRIST), BONE_LEFTWRIST_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i,0), BONE_ROOT_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_RIGHTHIP), BONE_RIGHTHIP_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_LEFTHIP), BONE_LEFTHIP_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_RIGHTKNEE), BONE_RIGHTKNEE_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_LEFTKNEE), BONE_LEFTKNEE_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_RIGHTANKLE), BONE_RIGHTANKLE_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_LEFTANKLE), BONE_LEFTANKLE_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_HEAD1), BONE_HEAD1_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_HEAD2), BONE_HEAD2_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_RIGHTFOOT), BONE_RIGHTFOOT_v);
				gamesa::W2S((Vector3&)gamesa::getPedBonePositionByID(i, BONE::BONE_LEFTFOOT), BONE_LEFTFOOT_v);


				ImGui::GetBackgroundDrawList()->AddLine({ BONE_RIGHTFOOT_v.x,BONE_RIGHTFOOT_v.y }, { BONE_RIGHTANKLE_v.x,BONE_RIGHTANKLE_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_LEFTFOOT_v.x,BONE_LEFTFOOT_v.y }, { BONE_LEFTANKLE_v.x,BONE_LEFTANKLE_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_HEAD1_v.x,BONE_HEAD1_v.y }, { BONE_HEAD2_v.x,BONE_HEAD2_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_HEAD1_v.x,BONE_HEAD1_v.y }, { enemyscreen.x,enemyscreen.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_HEAD2_v.x,BONE_HEAD2_v.y }, { enemyscreen.x,enemyscreen.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_ROOT_v.x,BONE_ROOT_v.y }, { BONE_UPPERTORSO_v.x,BONE_UPPERTORSO_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_ROOT_v.x,BONE_ROOT_v.y }, { BONE_LEFTHIP_v.x,BONE_LEFTHIP_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_ROOT_v.x,BONE_ROOT_v.y }, { BONE_RIGHTHIP_v.x,BONE_RIGHTHIP_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_LEFTKNEE_v.x,BONE_LEFTKNEE_v.y }, { BONE_LEFTHIP_v.x,BONE_LEFTHIP_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_RIGHTKNEE_v.x,BONE_RIGHTKNEE_v.y }, { BONE_RIGHTHIP_v.x,BONE_RIGHTHIP_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_LEFTKNEE_v.x,BONE_LEFTKNEE_v.y }, { BONE_LEFTANKLE_v.x,BONE_LEFTANKLE_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_RIGHTKNEE_v.x,BONE_RIGHTKNEE_v.y }, { BONE_RIGHTANKLE_v.x,BONE_RIGHTANKLE_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ enemyscreen.x,enemyscreen.y }, { BONE_UPPERTORSO_v.x,BONE_UPPERTORSO_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_UPPERTORSO_v.x,BONE_UPPERTORSO_v.y }, { BONE_LEFTSHOULDER_v.x,BONE_LEFTSHOULDER_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_UPPERTORSO_v.x,BONE_UPPERTORSO_v.y }, { BONE_RIGHTSHOULDER_v.x,BONE_RIGHTSHOULDER_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_LEFTSHOULDER_v.x,BONE_LEFTSHOULDER_v.y }, { BONE_LEFTELBOW_v.x,BONE_LEFTELBOW_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_RIGHTSHOULDER_v.x,BONE_RIGHTSHOULDER_v.y }, { BONE_RIGHTELBOW_v.x,BONE_RIGHTELBOW_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_LEFTELBOW_v.x,BONE_LEFTELBOW_v.y }, { BONE_LEFTWRIST_v.x,BONE_LEFTWRIST_v.y }, redColor, 1.f);
				ImGui::GetBackgroundDrawList()->AddLine({ BONE_RIGHTELBOW_v.x,BONE_RIGHTELBOW_v.y }, { BONE_RIGHTWRIST_v.x,BONE_RIGHTWRIST_v.y }, redColor, 1.f);
			}
		}
	}
}
