#pragma once
#include <Windows.h>
#include <iostream>
#include "sampinclude.h"




/*
*@brief PED bone ENUM
*/
enum BONE : uint8_t
{
	BONE_PELVIS1            = 1,
	BONE_PELVIS             = 2,
	BONE_SPINE1             = 3,
	BONE_UPPERTORSO         = 4,
	BONE_NECK               = 5,
	BONE_HEAD2              = 6,
	BONE_HEAD1              = 7,
	BONE_HEAD               = 8,
	BONE_RIGHTUPPERTORSO    = 21,
	BONE_RIGHTSHOULDER      = 22,
	BONE_RIGHTELBOW         = 23,
	BONE_RIGHTWRIST         = 24,
	BONE_RIGHTHAND          = 25,
	BONE_RIGHTTHUMB         = 26,
	BONE_LEFTUPPERTORSO     = 31,
	BONE_LEFTSHOULDER       = 32,
	BONE_LEFTELBOW          = 33,
	BONE_LEFTWRIST          = 34,
	BONE_LEFTHAND           = 35,
	BONE_LEFTTHUMB          = 36,
	BONE_LEFTHIP            = 41,
	BONE_LEFTKNEE           = 42,
	BONE_LEFTANKLE          = 43,
	BONE_LEFTFOOT           = 44,
	BONE_RIGHTHIP           = 51,
	BONE_RIGHTKNEE          = 52,
	BONE_RIGHTANKLE         = 53,
	BONE_RIGHTFOOT          = 54,
};

struct Vector3
{
	float x, y, z;
	bool valid;
};


struct getPlayerPedClass_t
{
	float pedPosX;
	float pedPosY;
	float pedPosZ;
	float Health;
	float Max_Health;
	float Armor;
	float CurrRotation;
	float TargetRotation;
	float RotationSpeed;

};

class PositionStructure
{
public:
	char pad_0000[48]; //0x0000
	Vector3 Position; //0x0030
	char pad_003C[4096]; //0x003C
}; //Size: 0x103C

class cPedClass
{
public:
	char pad_0000[20]; //0x0000
	PositionStructure* PointertoStruct; //0x0014
	char pad_0018[1320]; //0x0018
	float Health; //0x0540
	float Max_Health; //0x0544
	float Armor; //0x0548
	char pad_054C[12]; //0x054C
	float CurrRotation; //0x0558
	float TargetRotation; //0x055C
	float RotationSpeed; //0x0560
	char pad_0564[2780]; //0x0564
}; //Size: 0x1040



namespace gamesa
{
	/*
	*@brief typeof world to screen
	*/
	typedef bool(__cdecl* CXTHD)(Vector3& _3D, Vector3& _2D_output);
	typedef bool(__cdecl* CXTHD_2)(sampapi::CVector& _3D, sampapi::CVector & _2D_output);

	/*
	*@brief typeof get Bone position
	*/
	typedef int(__thiscall* getBonePositius)(void*, float*, int, bool);
	inline getBonePositius getBonePosition = reinterpret_cast<getBonePositius>(0x5E4280);


	inline DWORD sampAddr = ((DWORD)(GetModuleHandleA("samp.dll")));

	/*
	* @brief Converts 3D in 2D coords ( screen coords )
	*/
	inline CXTHD W2S = reinterpret_cast<CXTHD>(0x71DAB0);
	inline CXTHD_2 W2S_2 = reinterpret_cast<CXTHD_2>(0x71DAB0);



	/*
	* @brief Gets 3D ped coords in the Current pool
	* @return Returns Vector3 ( x, y, z)
	*/
	inline Vector3 getPlayerPositionByID(int id)
	{
		DWORD poolStart = *(DWORD*)0xB7CD98; // we get Dynamic address
		if (poolStart != NULL)
		{
			Vector3 pedPos{ 0 };
			DWORD addr = (poolStart + id * 0x7C4);
			DWORD checkPtr = *reinterpret_cast<DWORD*>(addr);
			if (checkPtr != NULL && !IsBadReadPtr((void*)checkPtr, sizeof(void*)))
			{
				cPedClass ourPed = *reinterpret_cast<cPedClass*>(addr);
				pedPos.x = ourPed.PointertoStruct->Position.x;
				pedPos.y = ourPed.PointertoStruct->Position.y;
				pedPos.z = ourPed.PointertoStruct->Position.z;
				if (pedPos.x > 0.f ||
					pedPos.y > 0.f ||
					pedPos.z > 0.f)
				{
					pedPos.valid = true;
				}
				return pedPos;
			}
			return pedPos;
		}
	}

	/*
	* @brief Gets Player PED class
	* @return Returns getPlayerPedClass_t ( health, max health, armor, position, etc. etc )
	*/
	inline getPlayerPedClass_t getPlayerPedClass(int id)
	{
		DWORD poolStart = *(DWORD*)0xB7CD98; // we get Dynamic address
		if (poolStart != NULL)
		{
			getPlayerPedClass_t pedInfo{ 0 };
			DWORD addr = (poolStart + id * 0x7C4);
			DWORD checkPtr = *reinterpret_cast<DWORD*>(addr);
			if (checkPtr != NULL && !IsBadReadPtr((void*)checkPtr, sizeof(void*)))
			{

				cPedClass ourPed = *reinterpret_cast<cPedClass*>(addr);
				pedInfo.Armor = ourPed.Armor;
				pedInfo.Health = ourPed.Health;
				pedInfo.CurrRotation = ourPed.CurrRotation;
				pedInfo.RotationSpeed = ourPed.RotationSpeed;
				pedInfo.TargetRotation = ourPed.TargetRotation;
				pedInfo.Max_Health = ourPed.Max_Health;
				if (ourPed.PointertoStruct->Position.x > 0.f ||
					ourPed.PointertoStruct->Position.y > 0.f ||
					ourPed.PointertoStruct->Position.z > 0.f) {
				}
				pedInfo.pedPosX = ourPed.PointertoStruct->Position.x;
				pedInfo.pedPosY = ourPed.PointertoStruct->Position.y;
				pedInfo.pedPosZ = ourPed.PointertoStruct->Position.z;
				return pedInfo;
			}

			return pedInfo;
		}
	}

	/*
	* @brief Returns an CPed*
	*/
	inline void* getPedById(int index)
	{
		uintptr_t poolStart = *(DWORD*)0xB7CD98;
		if (*(void**)(poolStart) != nullptr)
		{
			void* ped = (void*)(poolStart + index * 0x7C4);
			return ped;
		}
		return nullptr;
	}


	inline Vector3 getPedBonePositionByID(int id,int boneID)
	{
		Vector3 pedInfo{ 0 };
		DWORD poolStart = *(DWORD*)0xB7CD98; 
		if (poolStart != NULL)
		{
			Vector3 pedInfo{ 0 };
			DWORD addr = (poolStart + id * 0x7C4);
			DWORD checkPtr = *reinterpret_cast<DWORD*>(addr);
			if (checkPtr != NULL)
			{
				if ((void*)addr != nullptr && !IsBadReadPtr((void*)addr,(sizeof(void*))))
				{
					float position[3];
					getBonePosition((void*)addr, (float*)position, (int)boneID, true);
					pedInfo.x = position[0];
					pedInfo.y = position[1];
					pedInfo.z = position[2];
					return pedInfo;
				}
			}
		}
		return pedInfo;
	}
};



#pragma push(push,1)
struct stSAMPKeys
{
	uint8_t keys_primaryFire : 1;
	uint8_t keys_horn__crouch : 1;
	uint8_t keys_secondaryFire__shoot : 1;
	uint8_t keys_accel__zoomOut : 1;
	uint8_t keys_enterExitCar : 1;
	uint8_t keys_decel__jump : 1;			// on foot: jump or zoom in
	uint8_t keys_circleRight : 1;
	uint8_t keys_aim : 1;					// hydra auto aim or on foot aim
	uint8_t keys_circleLeft : 1;
	uint8_t keys_landingGear__lookback : 1;
	uint8_t keys_unknown__walkSlow : 1;
	uint8_t keys_specialCtrlUp : 1;
	uint8_t keys_specialCtrlDown : 1;
	uint8_t keys_specialCtrlLeft : 1;
	uint8_t keys_specialCtrlRight : 1;
	uint8_t keys__unused : 1;
};

struct stOnFootData
{
	uint16_t	sLeftRightKeys;
	uint16_t	sUpDownKeys;
	union
	{
		uint16_t			sKeys;
		struct stSAMPKeys	stSampKeys;
	};
	float		fPosition[3];
	float		fQuaternion[4];
	uint8_t		byteHealth;
	uint8_t		byteArmor;
	uint8_t		byteCurrentWeapon;
	uint8_t		byteSpecialAction;
	float		fMoveSpeed[3];
	float		fSurfingOffsets[3];
	uint16_t	sSurfingVehicleID;
	short		sCurrentAnimationID;
	short		sAnimFlags;
};

struct stInCarData
{
	uint16_t	sVehicleID;
	uint16_t	sLeftRightKeys;
	uint16_t	sUpDownKeys;
	union
	{
		uint16_t			sKeys;
		struct stSAMPKeys	stSampKeys;
	};
	float		fQuaternion[4];
	float		fPosition[3];
	float		fMoveSpeed[3];
	float		fVehicleHealth;
	uint8_t		bytePlayerHealth;
	uint8_t		byteArmor;
	uint8_t		byteCurrentWeapon;
	uint8_t		byteSiren;
	uint8_t		byteLandingGearState;
	uint16_t	sTrailerID;
	union
	{
		uint16_t	HydraThrustAngle[2];	//nearly same value
		float		fTrainSpeed;
	};
};

struct stAimData
{
	BYTE	byteCamMode;
	float	vecAimf1[3];
	float	vecAimPos[3];
	float	fAimZ;
	BYTE	byteCamExtZoom : 6;		// 0-63 normalized
	BYTE	byteWeaponState : 2;	// see eWeaponState
	BYTE	bUnk;
};

struct stTrailerData
{
	uint16_t	sTrailerID;
	float		fPosition[3];
	float		fQuaternion[4];
	float		fSpeed[3];
	float		fSpin[3];
};

struct stPassengerData
{
	uint16_t	sVehicleID;
	uint8_t		byteSeatID : 6;
	uint8_t		byteDriveBy : 1;
	uint8_t		byteCuffed : 1;
	uint8_t		byteCurrentWeapon;
	uint8_t		byteHealth;
	uint8_t		byteArmor;
	uint16_t	sLeftRightKeys;
	uint16_t	sUpDownKeys;
	union
	{
		uint16_t			sKeys;
		struct stSAMPKeys	stSampKeys;
	};
	float	fPosition[3];
};

struct stDamageData
{
	uint16_t	sVehicleID_lastDamageProcessed;
	int			iBumperDamage;
	int			iDoorDamage;
	uint8_t		byteLightDamage;
	uint8_t		byteWheelDamage;
};

struct stSurfData
{
	int			iIsSurfing;
	float		fSurfPosition[3];
	int			iUnk0;
	uint16_t	sSurfingVehicleID;
	uint32_t	ulSurfTick;
	struct stSAMPVehicle* pSurfingVehicle;
	int			iUnk1;
	int			iSurfMode;	//0 = not surfing, 1 = moving (unstable surf), 2 = fixed on vehicle
};

struct stUnoccupiedData
{
	int16_t sVehicleID;
	uint8_t byteSeatID;
	float	fRoll[3];
	float	fDirection[3];
	float	fPosition[3];
	float	fMoveSpeed[3];
	float	fTurnSpeed[3];
	float	fHealth;
};

struct stBulletData
{
	uint8_t		byteType;
	uint16_t	sTargetID;
	float		fOrigin[3];
	float		fTarget[3];
	float		fCenter[3];
	uint8_t		byteWeaponID;
};

struct stSpectatorData
{
	uint16_t	sLeftRightKeys;
	uint16_t	sUpDownKeys;
	union
	{
		uint16_t			sKeys;
		struct stSAMPKeys	stSampKeys;
	};
	float	fPosition[3];
};

struct stStatsData
{
	int iMoney;
	int iAmmo;	// ?
};

struct stHeadSync
{
	float	fHeadSync[3];
	int		iHeadSyncUpdateTick;
	int		iHeadSyncLookTick;
};
#pragma pack(pop)