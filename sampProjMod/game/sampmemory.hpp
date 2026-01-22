#pragma once
#include <Windows.h>

/*
*SAMP R5
*/



namespace SampTypes
{
	using sendMsg = void(__stdcall*)(char*, int, int);
};

namespace sampmemory
{
	/*
	*@brief Samp module base address
	*/
	uintptr_t g_sampBase = (uintptr_t)GetModuleHandle(L"samp.dll");

	/*
	*@brief Calls samp's "/quit" function
	*/
	void sampQuit()
	{
		(((DWORD(*)())(g_sampBase + 0x689E0))());
	}

	/*
	*@brief displays native game's Text
	*/
	void printGtaMessage(char* MSG, int time, int type)
	{
		(((void(__stdcall*)(char*, int, int))(g_sampBase + 0xA0CE0))(MSG,time,type));
	}

	/*
	*@brief add samp message
	*/
	void addTextMessage(std::string Text,...)
	{
		void* _thiss = (void*)(g_sampBase + 0x26EB80);
		(((char* (*)(int, const char* msg, ...))(g_sampBase + 0x680F0))(*(int*)_thiss, Text.c_str()));
	}
	
};