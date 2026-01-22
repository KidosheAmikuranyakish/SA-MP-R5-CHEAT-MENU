#include "Aiming.h"
#include <CWeapon.h>
#include <CCamera.h>
#include <CDraw.h>
#include <extensions/ScriptCommands.h>

Aiming* pAiming;

void Aiming::Update()
{
	float minDist = FLT_MAX;
	this->playerID = -1;
	this->object = -1;
	auto myPd = sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->m_pPed;
	float CircleX = ImGui::GetIO().DisplaySize.x * 0.5299999714f;
	float CircleY = ImGui::GetIO().DisplaySize.y * 0.4f;

	if (myPd)
	{
		auto wep = myPd->GetCurrentWeaponSlot();
		if (wep)
		{
			if (wep->m_eWeaponType == eWeaponType::WEAPONTYPE_SNIPERRIFLE)
			{
				CircleX = ImGui::GetIO().DisplaySize.x / 2.f;
				CircleY = ImGui::GetIO().DisplaySize.y / 2.f;
			}
		}
	}

	if (pConfig->ToggleSilent || pConfig->auto_pm || pConfig->auto_paramedico || pConfig->ToggleAimBot)
	{
		ImGui::GetForegroundDrawList()->AddCircle(
			{ CircleX + pConfig->AimX ,
			CircleY - pConfig->AimY },
			1.f,
			IM_COL32(255, 0, 0, 255),
			8, 2.f);
		ImGui::GetForegroundDrawList()->AddCircle(
			{ CircleX + pConfig->AimX ,CircleY - pConfig->AimY },
			pConfig->Radius,
			IM_COL32(255, 0, 0, 255),
			30);

		if (!pConfig->Object_Mode)
		{
			sampapi::v037r5::CPlayerPool* PlayerPool = sampapi::v037r5::RefNetGame()->GetPlayerPool();
			if (PlayerPool != nullptr)
			{

				for (int i = 0; i < sampapi::v037r5::CPlayerPool::MAX_PLAYERS; i++)
				{
					if (PlayerPool->GetPlayer(i) != nullptr)
					{
						auto ped = PlayerPool->GetPlayer(i)->m_pPed;
						auto localPed = PlayerPool->GetLocalPlayer()->m_pPed;
						if (localPed != nullptr)
						{
							if (ped != nullptr)
							{
								if (pConfig->IgnoreTeam && (PlayerPool->GetPlayer(i)->GetColorAsARGB() == PlayerPool->GetLocalPlayer()->GetColorAsARGB()))
									continue;

								sampapi::CVector enemyPos;
								ped->GetBonePosition(pConfig->target_Bone, &enemyPos);


								sampapi::CVector enemyScr{};
								gamesa::W2S_2(enemyPos, enemyScr);

								float distance = SMath::GetDistanceCoordsBetween(CircleX + pConfig->AimX, CircleY - pConfig->AimY, enemyScr.x, enemyScr.y);

								if (distance <= pConfig->Radius)
								{
									if (minDist == FLT_MAX || distance <= minDist)
									{
										minDist = distance;
										this->playerID = i;

										if (this->playerID != -1)
										{
											sampapi::CVector out{};
											sampapi::CVector scr{};
											sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(this->playerID)->m_pPed->GetBonePosition(pConfig->target_Bone, &out);
											gamesa::W2S_2(out, scr);
											ImGui::GetForegroundDrawList()->AddLine({ scr.x,scr.y }, { CircleX + pConfig->AimX ,CircleY - pConfig->AimY }, IM_COL32(255, 0, 0, 255), 2.f);
											break;
										}
									}
								}
							}
						}
					}
				}
			}
		}
		else
		{
			auto ObjectPool = sampapi::v037r5::RefNetGame()->GetObjectPool();
			if (ObjectPool) {
				for (int i = 0; i < sampapi::v037r5::CObjectPool::MAX_OBJECTS; i++)
				{
					if (ObjectPool != nullptr)
					{
						if (ObjectPool->Get(i) != nullptr)
						{
							if (ObjectPool->Get(i)->m_nModel == 1585)
							{
								auto ob = ObjectPool->Get(i);
								sampapi::CMatrix mat;
								ob->GetMatrix(&mat);
								mat.pos.x = 0.f;
								mat.pos.y = 0.f;
								mat.pos.z = 0.f;
								ob->SetMatrix(mat);
							}
							if (ObjectPool->Get(i)->m_nModel == 1583 || ObjectPool->Get(i)->m_nModel == 1584)
							{
								sampapi::CMatrix mat;
								ObjectPool->Get(i)->GetMatrix(&mat);
								sampapi::CVector Object_scr{};

								sampapi::CVector pos = {
									mat.pos.x,
									mat.pos.y,
									mat.pos.z + 1.f,
								};

								gamesa::W2S_2(pos, Object_scr);

								float distance = SMath::GetDistanceCoordsBetween(CircleX + pConfig->AimX, CircleY - pConfig->AimY, Object_scr.x, Object_scr.y);
								float dist_scr = SMath::GetDistanceCoordsBetween(CircleX + pConfig->AimX, CircleY - pConfig->AimY, Object_scr.x, Object_scr.y);

								if (distance <= pConfig->Radius)
								{
									if (minDist == FLT_MAX || distance < minDist)
									{
										minDist = distance;
										this->object = i;

										if (this->object != -1)
										{
											ImGui::GetForegroundDrawList()->AddText({ Object_scr.x,Object_scr.y }, IM_COL32(255, 2, 2, 255), "~[[^TARGET~^]]~");
										}
										break;
									}
								}
							}
						}
					}
				}
			}
		}
	}
}


void Aiming::SmoothAimbot()
{
	int iMode = TheCamera.m_aCams[0].m_nMode;
	bool bCrosshair = iMode == 53 || iMode == 7;
	if (pAiming->playerID != -1 && bCrosshair && (GetAsyncKeyState(VK_LBUTTON) & 0x8000) && pConfig->ToggleAimBot)
	{
		auto myPed = sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->m_pPed;
		unsigned char myWeapon = sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->m_pPed->GetCurrentWeaponSlot()->m_eWeaponType;
		auto Enemy = sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed;

		if (myPed)
		{
			CVector Origin = *TheCamera.GetGameCamPosition();
			sampapi::CVector tmpTarget = {};
			CVector Target = {};
			Enemy->GetBonePosition(pConfig->target_Bone, &tmpTarget);
			Target.x = tmpTarget.x;
			Target.y = tmpTarget.y;
			Target.z = tmpTarget.z;

			CVector Vectus = Origin - Target;

			float fFix = 0.f, fVecX = 0.f, fZ = 0.f, fX = 0.f;


			if (TheCamera.m_aCams[0].m_nMode == 53 || TheCamera.m_aCams[0].m_nMode == 55)
			{
				float fMult = tan(TheCamera.FindCamFOV() / 2.0f * 0.017453292f);
				fZ = M_PI - atan2(1.0f, fMult * ((1.0f - CCamera::m_f3rdPersonCHairMultY * 2.0f) * (1.0f / CDraw::ms_fAspectRatio)));
				fX = M_PI - atan2(1.0f, fMult * (CCamera::m_f3rdPersonCHairMultX * 2.0f - 1.0f));
			}
			else fX = fZ = M_PI / 2;

			if (myWeapon >= 22 && myWeapon <= 29 || myWeapon == 32) fFix = 0.04253f;
			else if (myWeapon == 30 || myWeapon == 31) fFix = 0.028f;
			else if (myWeapon == 33) fFix = 0.01897f;

			float fDistX = sqrt(Vectus.x * Vectus.x + Vectus.y * Vectus.y);


			if (Vectus.x <= 0.0 && Vectus.y >= 0.0 || Vectus.x >= 0.0 && Vectus.y >= 0.0)
				fVecX = (acosf(Vectus.x / fDistX) + fFix) - TheCamera.m_aCams[0].m_fHorizontalAngle;
			if (Vectus.x >= 0.0 && Vectus.y <= 0.0 || Vectus.x <= 0.0 && Vectus.y <= 0.0)
				fVecX = (-acosf(Vectus.x / fDistX) + fFix) - TheCamera.m_aCams[0].m_fHorizontalAngle;

			float fSmoothX = 
				pConfig->Lock_On 
				? fVecX
				:
				fVecX / (pConfig->AimBotSmoothness * 2.f);

			if (fSmoothX > -1.0 && fSmoothX < 0.5 && fVecX > -2.0 && fVecX < 2.0)
				TheCamera.m_aCams[0].m_fHorizontalAngle += fSmoothX;


			if (pConfig->ToggleLockY)
			{
				float fDistZ = sqrt(Vectus.x * Vectus.x + Vectus.y * Vectus.y);


				
				float fSmoothZ = pConfig->Lock_On ?
					atan2f(fDistZ, Vectus.z) - fZ - TheCamera.m_aCams[0].m_fVerticalAngle :

					(atan2f(fDistZ, Vectus.z) - fZ - TheCamera.m_aCams[0].m_fVerticalAngle) / (pConfig->AimBotSmoothness * 2);
				TheCamera.m_aCams[0].m_fVerticalAngle += fSmoothZ;
			}
		}
	}
}

void Aiming::Patch(void* dst, void* src, size_t size)
{
	DWORD oldprotect;
	VirtualProtect(dst, size, PAGE_READWRITE, &oldprotect);
	memcpy(dst, src, size);
	VirtualProtect(dst, size, oldprotect, &oldprotect);
}


bool __stdcall Aiming::hkFireInstantHit(void* this_, CEntity* pFiringEntity, CVector* pOrigin, CVector* pMuzzle, CEntity* pTargetEntity, CVector* pTarget, CVector* pVec, bool bCrossHairGun, bool bCreateGunFx)
{
	if (pFiringEntity == (CEntity*)sampapi::v037r5::RefGame()->m_pPlayerPed->m_pGameEntity && (pAiming->playerID != -1 || pAiming->object != -1) && pConfig->ToggleSilent)
	{
		if (!pConfig->Object_Mode){
			sampapi::CVector vec{};
			if (pConfig->target_Bone == 8)
			{
				int rand_num = pAiming->generateRandomInt(1, 3);
				if (rand_num == 1)
				{
					sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed->GetBonePosition((pConfig->target_Bone-1), &vec);
				}
				else if (rand_num == 2)
				{
					sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed->GetBonePosition(pConfig->target_Bone, &vec);
				}
				else if (rand_num == 3)
				{
					sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed->GetBonePosition((pConfig->target_Bone+1), &vec);
				}
			}
			else if (pConfig->target_Bone == 51)
			{
				int rand_num = pAiming->generateRandomInt(1, 2);
				if (rand_num == 1)
				{
					sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed->GetBonePosition(pConfig->target_Bone, &vec);
				}
				else if (rand_num == 2)
				{
					sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed->GetBonePosition(41, &vec);
				}
			}
			else if (pConfig->target_Bone == 54)
			{
				int rand_num = pAiming->generateRandomInt(1, 2);
				if (rand_num == 1)
				{
					sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed->GetBonePosition(pConfig->target_Bone, &vec);
				}
				else if (rand_num == 2)
				{
					sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed->GetBonePosition(44, &vec);
				}
			}

			pTargetEntity = (CEntity*)sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed;


			static CVector vecTarget;

			float rand1 = pAiming->generateRandomFloat(0.f, 0.2f);
			float rand2 = pAiming->generateRandomFloat(0.f, 0.1f);
			float rand3 = pAiming->generateRandomFloat(0.f, 0.1f);


			vecTarget.x = (vec.x + rand3);
			vecTarget.y = (vec.y + rand2);
			vecTarget.z = (vec.z + rand1);

			pTarget = &vecTarget;
		


			pAiming->Patch((void*)0x740B4E, pConfig->IgnoreEverything ? (void*)"\x6A\x00\x6A\x00" : (void*)"\x6A\x01\x6A\x01", 4); // Sem colisão
			pAiming->Patch((void*)0x8D610F, pConfig->NoRecoil ? (void*)"\xBE\x00\x00\x00\x00" : (void*)"\xBE\x00\x00\x40\x3F", 5); // sem recuo
			*(float*)(0x8D6114) = (float)(pConfig->SilentAccuracy / 20.f); // Precisão
		}


		// Object Silent aim
		else {
			auto pool = sampapi::v037r5::RefNetGame()->GetObjectPool();
			if (pAiming->object != -1)
			{

				static CVector vecTargetObj;
				sampapi::CMatrix mat;
				pool->Get(pAiming->object)->GetMatrix(&mat);

				vecTargetObj.x = mat.pos.x;
				vecTargetObj.y = mat.pos.y;
				vecTargetObj.z = mat.pos.z + 1.5f;

				pTarget = &vecTargetObj;
				auto myPed = sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->m_pPed;
			}
		}
	}
	else
	{
		//restore se não for eu atirando.
		pAiming->Patch((void*)0x740B4E,(void*)"\x6A\x01\x6A\x01", 4); // Sem colisão
		*(float*)(0x8D6114) = 5.f;
	}
	return pAiming->oFireInstantHit(this_, pFiringEntity, pOrigin, pMuzzle, pTargetEntity, pTarget, pVec, bCrossHairGun, bCreateGunFx);
}

float __cdecl Aiming::hkTargetWeaponRangeMultiplier(CEntity* pVictim, CEntity* pOwner)
{

	if (pOwner == (CEntity*)sampapi::v037r5::RefGame()->m_pPlayerPed->m_pGameEntity)
	{
		return 100.f;
	}
	return pAiming->oTargetWeaponRangeMultiplier(pVictim, pOwner);
}

bool __cdecl Aiming::hkAddBullet(CEntity* pCreator, eWeaponType weaponType, CVector vecPosition, CVector vecVelocity)
{
	if (pCreator == (CEntity*)sampapi::v037r5::RefGame()->m_pPlayerPed->m_pGameEntity && (pAiming->playerID != -1 || pAiming->object != -1) && pConfig->ToggleSilent)
	{
		if (!pConfig->Object_Mode)
		{
			float rand1 = pAiming->generateRandomFloat(0.f, 0.1f);
			float rand2 = pAiming->generateRandomFloat(0.f, 0.1f);
			float rand3 = pAiming->generateRandomFloat(0.f, 0.1f);
			sampapi::CVector out{};
			sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetPlayer(pAiming->playerID)->m_pPed->GetBonePosition(pConfig->target_Bone, &out);
			CVector Vector{
				(out.x + rand1) - vecPosition.x,
				(out.y + rand2) - vecPosition.y,
				(out.z + rand3) - vecPosition.z,
			};


			vecVelocity = Vector;
			if(pConfig->IgnoreEverything) pAiming->Patch((void*)0x736212, (void*)"\x6A\x00\x6A\x00", 4);
		}
		else
		{
			auto pool = sampapi::v037r5::RefNetGame()->GetObjectPool();
			if (pAiming->object != -1)
			{

				static CVector vecTargetObj;
				sampapi::CMatrix mat;
				pool->Get(pAiming->object)->GetMatrix(&mat);

				vecTargetObj.x = mat.pos.x;
				vecTargetObj.y = mat.pos.y;
				vecTargetObj.z = mat.pos.z + 1.5f;

				CVector Vector{
				vecTargetObj.x - vecPosition.x,
				vecTargetObj.y - vecPosition.y,
				vecTargetObj.z - vecPosition.z,
				};
				vecVelocity = Vector;
			}
		}
	}
	else
		pAiming->Patch((void*)0x736212, (void*)"\x6A\x01\x6A\x01", 4);

	return pAiming->oAddBullet(pCreator,weaponType, vecPosition, vecVelocity);
}
