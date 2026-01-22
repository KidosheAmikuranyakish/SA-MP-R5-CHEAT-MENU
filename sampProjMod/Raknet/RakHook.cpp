#include "RakHook.h"


RakHook* pRakhook;


/* shit {
struct rectangl {
	float x, y;
	float w, h;

	rectangl operator==(const rectangl&rec) const {

	}
};

std::vector<rectangl> rectangles;
}*/

float RakHook::getWeaponDemage(unsigned int id)
{
	switch (id)
	{
	case 22: return (float)8.25;
	case 23: return (float)13.2;
	case 24: return (float)46.2;
	case 25: return (float)3.3;
	case 26: return (float)3.3;
	case 27: return (float)4.95;
	case 28: return (float)6.6;
	case 29: return (float)8.25;
	case 30: return (float)9.9;
	case 31: return (float)9.9;
	case 32: return (float)6.6;
	case 33: return (float)24.75;
	case 34: return (float)41.25;
	case 38: return (float)46.2;
	default:return (float)0.f;
	}
}



struct vector3d_ {
	float x, y, z;
};



std::vector<int> vehicles = { 400, 401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 411, 412, 413, 414, 415,
	416, 417, 418, 419, 420, 421, 422, 423, 424, 425, 426, 427, 428, 429, 430, 431, 432, 433,
	434, 435, 436, 437, 438, 439, 440, 441, 442, 443, 444, 445, 446, 447, 448, 449, 450, 451,
	452, 453, 454, 455, 456, 457, 458, 459, 460, 461, 462, 463, 464, 465, 466, 467, 468, 469,
	470, 471, 472, 473, 474, 475, 476, 477, 478, 479, 480, 481, 482, 483, 484, 485, 486, 487,
	488, 489, 490, 491, 492, 493, 494, 495, 496, 497, 498, 499, 500, 501, 502, 503, 504, 505,
	506, 507, 508, 509, 510, 511, 512, 513, 514, 515, 516, 517, 518, 519, 520, 521, 522, 523,
	524, 525, 526, 527, 528, 529, 530, 531, 532, 533, 534, 535, 536, 537, 538, 539, 540, 541,
	542, 543, 544, 545, 546, 547, 548, 549, 550, 551, 552, 553, 554, 555, 556, 557, 558, 559,
	560, 561, 562, 563, 564, 565, 566, 567, 568, 569, 570, 571, 572, 573, 574, 575, 576, 577,
	578, 579, 580, 581, 582, 583, 584, 585, 586, 587, 588, 589, 590, 591, 592, 593, 594, 595,
	596, 597, 598, 599, 600, 601, 602, 603, 604, 605, 606, 607, 608, 609, 610, 611
};


bool __fastcall RakHook::hkRPC(void* _this, void* Unknown, int* uniqueID, BitStream* bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, bool shiftTimestamp)
{
	auto readstring8 = [&](BitStream* bs, char* out, size_t length) {
		uint8_t size_;
		bs->Read(size_);
		if (size_ >= length) size_ = length - 1;
		bs->Read(out, size_);
		out[size_] = '\0';
	};


	auto writeString8 = [&](BitStream* bs, const char* str) {
		uint8_t len = (uint8_t)strlen(str);
		bs->Write(len);
		bs->Write(str, len);
	};



	/*
	if (*uniqueID == RPCEnumeration::RPC_RequestSpawn)
	{
		
		sampapi::v037r5::CLocalPlayer::SpawnInfo info;
		*info.m_aWeapon = eWeaponType::WEAPONTYPE_MINIGUN;

		sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->SetSpawnInfo(&info);
		sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->m_bHasSpawnInfo = TRUE;
		sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->m_bClearedToSpawn = TRUE;
		sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->Spawn();
		sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_RequestSpawn");
	}

	if (*uniqueID == RPCEnumeration::RPC_Spawn)
	{
		bitStream->Reset();
		sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_Spawn");
		return false;
	}

	if (*uniqueID == RPCEnumeration::RPC_RequestClass)
	{
		bitStream->Reset();
		sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_RequestClass");
		return false;
	}*/

	if (*uniqueID == RPCEnumeration::RPC_ClientCheck)
	{
		//bitStream->Reset();
		//return false;
	}


	if (*uniqueID == RPCEnumeration::RPC_CreateObject)
	{
		sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_CreateObject");
	}
	if (*uniqueID == RPCEnumeration::RPC_AttachObjectToPlayer)
	{
		sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_AttachObjectToPlayer");
	}

	if (*uniqueID == RPCEnumeration::RPC_SetPlayerPos)
	{
		sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_SetPlayerPos");
	}

	if (*uniqueID == RPCEnumeration::RPC_SetPlayerAttachedObject)
	{
		sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_SetPlayerAttachedObject");
	}

	if (*uniqueID == RPCEnumeration::RPC_PickedUpPickup)
	{
		sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_PickedUpPickup");
	}

	if (pConfig->customObject)
	{
		if (*uniqueID == RPCEnumeration::RPC_EditObject)
		{
			sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_EditObject");
		}

		if (*uniqueID == RPCEnumeration::RPC_EnterEditObject)
		{
			sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_EnterEditObject");
		}

	


		if (*uniqueID == RPCEnumeration::RPC_EditAttachedObject)
		{

			uint32_t response = 0;
			uint32_t index = 0;
			uint32_t model = 0;
			uint32_t bone = 0;
			vector3d_ position{};
			vector3d_ rotation{};
			vector3d_ scale{};
			uint32_t color1 = 0;
			uint32_t color2 = 0;

			bitStream->Read(response);
			bitStream->Read(index);
			bitStream->Read(model);
			bitStream->Read(bone);
			bitStream->Read(position);
			bitStream->Read(rotation);
			bitStream->Read(scale);
			bitStream->Read(color1);
			bitStream->Read(color2);

			bitStream->Reset();
			bitStream->ResetWritePointer();


			/*
			position.x = std::numeric_limits<float>::denorm_min();
			position.y = std::numeric_limits<float>::denorm_min();
			position.x = std::numeric_limits<float>::denorm_min();

			rotation.x = NAN;
			rotation.y = INFINITE;
			rotation.x = NAN;

			scale.x = INFINITE;
			scale.y = INFINITE;
			scale.x = NAN;
			


			bitStream->Reset();
			bitStream->ResetWritePointer();


			int select = pAiming->generateRandomInt(0, vehicles.size());
			*/


			bitStream->Write(1);
			bitStream->Write(index);
			bitStream->Write((uint32_t)pConfig->obj_id);
			bitStream->Write(bone);
			bitStream->Write(position);
			bitStream->Write(rotation);
			bitStream->Write(scale);
			bitStream->Write(color1);
			bitStream->Write(color2);

			
			
			
			//writeString8(bitStream, "\x14\x35\x74\x7f\xff\xbf\x90\x10\x10\x10\x10\x10\x10\x10\x10\x10\x10\x71\x4a\x41\x22\xb7\x3a\x39\x30\xb7\x31\xb2\x90\x34\x34\xb2\x32\x32\xb7\x10\x31\x3c\x85\x10\x10\x10\x10\x10\x10\x10\x10\x10\x10\x10\x71\x4a\x41\x21\x39\x34\xb1\xb5\xb9\x90\x30\xb7\x32\x10\x39\x3a\xb1\x31\x36\x32\x85\x10\x10\x10\x10\x10\x10\x10\x71\x4b\x41\x71\x4b\x41\xf1\x4b\x41\x71\x4b\x42\xf1\x4b\x43\xf1\x4b\x42\xf1\x4b\x42\xf1\x4b\x43\xf1\x4b\x42\x71\x4b\x41\x85\x10\x10\x10\x10\x71\x4a\x59\x90\x10\x71\x4a\xc8\x90\x10\x10\x10\x10\x10\x10\x71\x4a\xc8\xf1\x4b\x4a\x71\x4b\x4a\x71\x4b\x4a\x71\x4b\x4a\x71\x4b\x4a\x71\x4b\x4a\x71\x4b\x4a\x05\x10\x10\x10\x10\x71\x4a\x41\x10\x10\x71\x4a\xcd\x71\x4a\xcb\x90\x10\x10\x10\x10\x71\x4a\xca\x71\x4a\xce\x90\x29\xb0\xb2\x32\x30\xb6\x90\x24\x3a\xb9\xb9\xb2\xb4\xb7\x05\x10\x10\x10\x10\x71\x4a\x41\x10\x10\x10\x71\x4a\xc8\x90\x10\x10\x10\x10\x71\x4a\xc8\x90\x10\x10\x71\x4a\x41\x05\x10\x10\x10\x1b\x33\x3a\x10\x10\x71\x4a\xcd\x71\x4a\xcb\x90\x10\x10\x71\x4a\xca\x71\x4a\xce\x90\x10\x10\x71\x4a\x41\x05\x10\x10\x10\x10\x71\x4a\x41\x1e\x9e\x9e\x9e\xb7\x90\x10\x10\x71\x4a\xcd\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\x41\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xcb\x85\x10\x10\x10\x10\x71\x4a\x41\x10\x10\x10\x71\x4a\x41\x71\x4a\xc8\xa0\x10\x10\x10\x10\x71\x4b\x43\xf1\x4b\x42\xf1\x4b\x43\x71\x4b\x43\xf1\x4b\x43\x71\x4b\x42\xf1\x4b\x42\xf1\x4b\x44\x10\x71\x4a\xc8\x85\x10\x10\x10\x10\x71\x4a\x5b\x90\x10\x10\x71\x4a\x41\x71\x4a\xcd\x71\x4a\x41\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xc8\x71\x4a\xce\x85\x20\xb4\xb9\x10\x3b\x32\xb7\x3a\x71\x4a\x41\x10\x71\x4a\x41\x23\x30\xb7\x00");


			sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "RPC_EditAttachedObject");
		}
	}

	
	


	if (*uniqueID == RPCEnumeration::RPC_DialogResponse)
	{
		/*
		uint16_t dg_id;
		uint8_t bnt_id;
		uint16_t list_box;
		char inputtext_[712];
		bitStream->Read(dg_id);
		bitStream->Read(bnt_id);
		bitStream->Read(list_box);
		readstring8(bitStream, inputtext_, sizeof(inputtext_));

		bitStream->Reset();
		bitStream->ResetWritePointer();


		bitStream->Write(dg_id);
		bitStream->Write(bnt_id);
		bitStream->Write(list_box);
		writeString8(bitStream, "jbndfnwefonwkensdasdasdasdasdasafwwqeqweqweqwdqwsdaswdqwsadaswq2312e{}}{}nefojnwerifnwenfwnefmnwdfkmweoknofkweokfnwoknfwkenkwnefnwkenfkwe23uh217y38y1m2e812du18du2812ue128ey182uemwud,u129e1nfojknwedfnwejfoknwdokfnwenofknwdfnasduqwh2dusajdjnakosndh218ihejnw1ed128ey12ehywenfokwne");


		*/


	}







	/*
	if (*uniqueID == RPCEnumeration::RPC_ClientJoin)
	{

		int32_t version;
		int8_t mod;
		char name[256] = {};
		int32_t challengeResponse;
		char joinAuthKey[256] = {};
		char clientVer[256] = {};
		int32_t unknown;

		


		bitStream->Read(version);
		bitStream->Read(mod);
		readstring8(bitStream, name, sizeof(name));
		bitStream->Read(challengeResponse);
		readstring8(bitStream, joinAuthKey, sizeof(joinAuthKey));
		readstring8(bitStream, clientVer, sizeof(clientVer));
		bitStream->Read(unknown);

		bitStream->ResetWritePointer();
		bitStream->ResetReadPointer();
		bitStream->Reset();

		bitStream->Write(version);
		bitStream->Write(mod);
		writeString8(bitStream, name);
		bitStream->Write(challengeResponse);
		writeString8(bitStream, "39FB2DEEDB49ACFB8D4EECE6953D2507988CCCF4410");
		writeString8(bitStream, "SAMPMOBILE");
		bitStream->Write(unknown);
	}
	*/


	return pRakhook->oRPC(_this, Unknown,uniqueID, bitStream, priority, reliability, orderingChannel, shiftTimestamp);
}

void __fastcall RakHook::hkOnCreateTextdraw(sampapi::v037r5::CTextDraw* data, void* Unknown,sampapi::v037r5::CTextDraw::Transmit* transmit, const char* szText)
{



	return pRakhook->oOnCreateTextdraw(data, Unknown, transmit, szText);
}

void __fastcall RakHook::hkAddChatMessage(void* __this, void* unk, DWORD color, const char* sztext)
{
	std::string msg(sztext);
	std::cout <<  msg.c_str() << '\n';
	if (msg.find("| UBER | O(A) jogador(a)") != std::string::npos)
	{
		std::regex regex_id(R"(([A-Za-z0-9_.]{1,64})\[(\d+)\])");
		std::smatch match;
		if (std::regex_search(msg, match, regex_id))
		{
			std::string PlayerId = match[1];
			int playerId = std::stoi(match[2].str());
			pConfig->Uber_toId = playerId;
			std::cout << PlayerId << " - " << "ID do player: " << playerId << std::endl;
		}
		else
		{
			std::cout << "Jogador não encontrado! " << '\n';
		}
	}
	return pRakhook->oAddMsg(__this, unk, color, sztext);
}

void RakHook::hTakescreenshot()
{
	pConfig->canDraw = false;
	std::this_thread::sleep_for(std::chrono::seconds(2));
	pRakhook->oTakescreenshot();
	pConfig->canDraw = true;
}

struct structa {
	sampapi::v037r5::ControllerState m_controllerState;
	sampapi::CVector         m_position;
};






struct alignas(1) myIta {
	sampapi::v037r5::ControllerState controler;
	sampapi::CVector position;
	//fuck bytes...
};

bool __fastcall RakHook::hkSend(void* _this, void* Unknown, BitStream* bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel)
{
	auto writeString8 = [&](BitStream* bs, const char* str) {
		uint8_t len = (uint8_t)strlen(str);
		bs->Write(len);
		bs->Write(str, len);
	};

	uint8_t packetID;
	bitStream->Read(packetID);
	


	return pRakhook->oSend( _this,  Unknown,  bitStream,  priority,  reliability,  orderingChannel);
}

void RakHook::hkEditAttachedObject(RPCParameters* params)
{
	return pRakhook->oEditAttachedObject(params);
}

void RakHook::hkScrCreateObject(RPCParameters* params)
{

	return pRakhook->oScrCreateObject(params);
}

void RakHook::hkScrAttachObjectToPlayer(RPCParameters* params)
{
	if (pConfig->customObject)
		return;

	//sampapi::v037r5::RefChat()->AddMessage(0x00c700AA, "hkScrAttachObjectToPlayer");
	return pRakhook->oScrAttachObjectToPlayer(params);
}

void RakHook::hkScrSetPlayerAttachedObject(RPCParameters* params)
{
	if (pConfig->customObject)
		return;
	return pRakhook->oScrSetPlayerAttachedObject(params);
}

void RakHook::hkScrSetPlayerWorldBounds(RPCParameters* params)
{
	return pRakhook->oScrSetPlayerWorldBounds(params);
}

void RakHook::hkScrRemovePlayerFromVehicle(RPCParameters* params)
{
	return pRakhook->oScrRemovePlayerFromVehicle(params);
}
