#pragma once
#include "../game/sampinclude.h"
#include "../Config/Config.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_internal.h"
#include "../game/memorysa.hpp"
#include "../utils/math.h"
#include "../include/detours.h"
#include <CVector.h>
#include <CEntity.h>
#include <Windows.h>
#include <CVehicle.h>
#include <cstdlib> 
#include <vector>
#include <algorithm>
#include <ctime> 



#define M_PI 3.14159265358979323846




class Aiming
{
public:
	Aiming()
	{
		oFireInstantHit = (tFireInstantHit)(g_SampBase + 0xB64E0);
		oTargetWeaponRangeMultiplier = (tTargetWeaponRangeMultiplier)(0x73B380);
		oAddBullet = (tAddBullet)(g_SampBase + 0xA58F0);

		DetourRestoreAfterWith();
		DetourTransactionBegin();
		DetourUpdateThread(GetCurrentThread());
		DetourAttach(&(PVOID&)oFireInstantHit, (PVOID)&hkFireInstantHit);
		DetourAttach(&(PVOID&)oTargetWeaponRangeMultiplier, (PVOID)&hkTargetWeaponRangeMultiplier);
		DetourAttach(&(PVOID&)oAddBullet, (PVOID)&hkAddBullet);
		DetourTransactionCommit();
	}
	~Aiming(){}
	unsigned int playerID = -1;
	unsigned int object = -1;
	void Update();
	void SmoothAimbot();
	float generateRandomFloat(float min, float max)
	{
		float random_val = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
		return min + random_val * (max - min);
	}

	unsigned int generateRandomInt(unsigned int min, unsigned int max)
	{
		return (rand() % (max - min + 1)) + min;
	}

private:

	std::vector<int> Cops = {190,191,265,266,267,280,281,282,283,284,285,286,287,288,300 ,301,302,303,304,305,306,307,308,309,310,311,
	163 ,164 ,165 ,166 ,150 ,57, 147 ,187};



	void Patch(void* dst, void* src, size_t size);
	float DistanceToPoint(sampapi::CVector TwoPoint, sampapi::CVector ourPos) noexcept
	{
		return sqrtf(powf(TwoPoint.x - ourPos.x, 2.0f) + powf(TwoPoint.y - ourPos.y, 2.0f));
	}


	//Samp Fire Instant Hit
	uintptr_t g_SampBase = (uintptr_t)GetModuleHandleA("samp.dll");
	typedef bool(__stdcall* tFireInstantHit)(void*, CEntity*, CVector*, CVector*, CEntity*, CVector*, CVector*, bool, bool);
	tFireInstantHit oFireInstantHit;
	static bool __stdcall hkFireInstantHit(void* this_, CEntity* pFiringEntity, CVector* pOrigin, CVector* pMuzzle, CEntity* pTargetEntity, CVector* pTarget, CVector* pVec, bool bCrossHairGun, bool bCreateGunFx);


	//Range Multiplier
	typedef float(__cdecl* tTargetWeaponRangeMultiplier)(CEntity*, CEntity*);
	tTargetWeaponRangeMultiplier oTargetWeaponRangeMultiplier;
	static float __cdecl hkTargetWeaponRangeMultiplier(CEntity* pVictim, CEntity* pOwner);

	



	//Samp add Bullet
	typedef bool (__cdecl* tAddBullet)(CEntity*, eWeaponType, CVector, CVector );
	tAddBullet oAddBullet;
	static bool __cdecl hkAddBullet(CEntity* pCreator, eWeaponType weaponType, CVector vecPosition, CVector vecVelocity);

	
	typedef bool(__fastcall* tAddProjectile)(CEntity* creator, eWeaponType weaponType, CVector posn, float force, CVector* direction, CEntity* victim);

};

extern Aiming* pAiming;


