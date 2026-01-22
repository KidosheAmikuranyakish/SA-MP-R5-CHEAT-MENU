#pragma once
#include <thread> 
#include <chrono>
#include "BitStream.h"
#include "RakClient.h"
#include <iostream>
#include "../Raknet/RakClient.h"
#include "../include/detours.h"
#include "../game/sampinclude.h"
#include "../Config/Config.h"
#include "../Aim/Aiming.h"
#include "../images/Stars.png.h"
#include <CWeapon.h>
#include <vector>
#include <string>
#include <regex>
#include <game_sa/CHud.h>
#include <CTxdStore.h>
#include <CClumpModelInfo.h>
#include <game_sa/CHudColours.h>


class RakHook
{
public:
	RakHook()
	{

		printf("Loaded...");

		oRPC = (tRPC)(g_SampBase + 0x34620);
		oSend = (tSend)(g_SampBase + 0x342E0);
		oAddMsg = (tAddChatMessage)(g_SampBase + 0x68170);
		oOnCreateTextdraw = (tOnCreateTextdraw)(g_SampBase + 0xB36E0);
		oTakescreenshot = (tTakescreenshot)(g_SampBase + 0x755C0);

		oEditAttachedObject = (EditAttachedObject_t)(g_SampBase + 0x117E0);
		oScrCreateObject = (ScrCreateObject_t)(g_SampBase + 0x1B340);
		oScrAttachObjectToPlayer = (ScrAttachObjectToPlayer_t)(g_SampBase + 0x1C6A0);
		oScrSetPlayerAttachedObject = (ScrSetPlayerAttachedObject_t)(g_SampBase + 0x18F00);
		oScrSetPlayerWorldBounds = (ScrSetPlayerWorldBounds_t)(g_SampBase + 0x1A410);
		oScrRemovePlayerFromVehicle = (ScrRemovePlayerFromVehicle_t)(g_SampBase + 0x17FF0);


		DetourRestoreAfterWith();
		DetourTransactionBegin();
		DetourUpdateThread(GetCurrentThread());
		DetourAttach(&(PVOID&)oRPC, (PVOID)&hkRPC);
		DetourAttach(&(PVOID&)oSend, (PVOID)&hkSend);
		DetourAttach(&(PVOID&)oAddMsg, (PVOID)&hkAddChatMessage);
		DetourAttach(&(PVOID&)oOnCreateTextdraw, (PVOID)&hkOnCreateTextdraw);
		DetourAttach(&(PVOID&)oTakescreenshot, (PVOID)&hTakescreenshot);


		DetourAttach(&(PVOID&)oScrRemovePlayerFromVehicle, (PVOID)&hkScrSetPlayerWorldBounds);
		DetourAttach(&(PVOID&)oScrSetPlayerWorldBounds, (PVOID)&hkScrSetPlayerWorldBounds);
		DetourAttach(&(PVOID&)oEditAttachedObject, (PVOID)&hkEditAttachedObject);
		DetourAttach(&(PVOID&)oScrCreateObject, (PVOID)&hkScrCreateObject);
		DetourAttach(&(PVOID&)oScrAttachObjectToPlayer, (PVOID)&hkScrAttachObjectToPlayer);
		DetourAttach(&(PVOID&)oScrSetPlayerAttachedObject, (PVOID)&hkScrSetPlayerAttachedObject);


		DetourTransactionCommit();
	}
	~RakHook()
	{
		DetourRestoreAfterWith();
		DetourTransactionBegin();
		DetourUpdateThread(GetCurrentThread());
		DetourDetach(&(PVOID&)oRPC, (PVOID)&hkRPC);
		DetourDetach(&(PVOID&)oSend, (PVOID)&hkSend);
		DetourDetach(&(PVOID&)oAddMsg, (PVOID)&hkAddChatMessage);
		DetourDetach(&(PVOID&)oOnCreateTextdraw, (PVOID)&hkOnCreateTextdraw);
		DetourDetach(&(PVOID&)oTakescreenshot, (PVOID)&hTakescreenshot);
		DetourDetach(&(PVOID&)oScrRemovePlayerFromVehicle, (PVOID)&hkScrSetPlayerWorldBounds);
		DetourDetach(&(PVOID&)oScrSetPlayerWorldBounds, (PVOID)&hkScrSetPlayerWorldBounds);
		DetourDetach(&(PVOID&)oEditAttachedObject, (PVOID)&hkEditAttachedObject);
		DetourDetach(&(PVOID&)oScrCreateObject, (PVOID)&hkScrCreateObject);
		DetourDetach(&(PVOID&)oScrAttachObjectToPlayer, (PVOID)&hkScrAttachObjectToPlayer);
		DetourDetach(&(PVOID&)oScrSetPlayerAttachedObject, (PVOID)&hkScrSetPlayerAttachedObject);
		DetourTransactionCommit();
	}
private:
	float getWeaponDemage(unsigned int id);

	uintptr_t g_SampBase = (uintptr_t)GetModuleHandleA("samp.dll");

	typedef bool(__fastcall* tRPC)(void* , void* , int* , BitStream* , PacketPriority , PacketReliability , char , bool );
	tRPC oRPC;
	static bool __fastcall hkRPC(void* _this, void* Unknown, int* uniqueID, BitStream* bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, bool shiftTimestamp);

	//On Texdraw Show

	typedef void(__fastcall* tOnCreateTextdraw)(sampapi::v037r5::CTextDraw*, void* , sampapi::v037r5::CTextDraw::Transmit*, const char*);
	static void __fastcall hkOnCreateTextdraw(sampapi::v037r5::CTextDraw* data,void* Unknown, sampapi::v037r5::CTextDraw::Transmit* transmit, const char* szText);
	tOnCreateTextdraw oOnCreateTextdraw;

											// this, unk, color, text
	typedef void(__fastcall* tAddChatMessage)(void*, void*,DWORD, const char* sztext);
	static void __fastcall hkAddChatMessage(void* __this, void* unk, DWORD color, const char* sztext);
	tAddChatMessage oAddMsg;
 

	//On Screenshot Taken
	typedef void(* tTakescreenshot)();
	tTakescreenshot oTakescreenshot;
	static void hTakescreenshot();



	typedef bool (__fastcall *tSend)(void* , void* , BitStream* , PacketPriority , PacketReliability , char );
	tSend oSend;
	static bool __fastcall hkSend(void* _this, void* Unknown, BitStream* bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel);


	// RPC Handlers


	typedef void(*EditAttachedObject_t)(RPCParameters* params);
	typedef void(*ScrCreateObject_t)(RPCParameters* params);
	typedef void(*ScrAttachObjectToPlayer_t)(RPCParameters* params);
	typedef void(*ScrSetPlayerAttachedObject_t)(RPCParameters* params);
	typedef void(*ScrSetPlayerWorldBounds_t)(RPCParameters* params);
	typedef void(*ScrRemovePlayerFromVehicle_t)(RPCParameters* params);

	EditAttachedObject_t oEditAttachedObject;
	ScrCreateObject_t oScrCreateObject;
	ScrAttachObjectToPlayer_t oScrAttachObjectToPlayer;
	ScrSetPlayerAttachedObject_t oScrSetPlayerAttachedObject;
	ScrSetPlayerWorldBounds_t oScrSetPlayerWorldBounds;
	ScrRemovePlayerFromVehicle_t oScrRemovePlayerFromVehicle;


	static void hkEditAttachedObject(RPCParameters* params);
	static void hkScrCreateObject(RPCParameters* params);
	static void hkScrAttachObjectToPlayer(RPCParameters* params);
	static void hkScrSetPlayerAttachedObject(RPCParameters* params);
	static void hkScrSetPlayerWorldBounds(RPCParameters* params);
	static void hkScrRemovePlayerFromVehicle(RPCParameters* params);
};


extern RakHook* pRakhook;
