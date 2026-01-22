#include "Hud.h"

Hud* pHud;

void Hud::RenderHud(LPDIRECT3DDEVICE9 pDevice)
{
	InitFonts(pDevice);


	
	DWORD *currentMoney = (DWORD*)0xB7CE50;

	DWORD Addr = *(DWORD*)((DWORD)GetModuleHandleA("samp.dll") + 0x26EB80); // obter endereço principal
	DWORD SampHudMode = *(DWORD*)(Addr + 0x8); // ler o modo





	

	float Armour = 0.f;
	float Health = 0.f;
	float Stamina = 5.f;
	unsigned int Ammo = 0;
	unsigned int AmmoInClip = 0;
	unsigned int currentWeapon = 0;
	auto localPed = sampapi::v037r5::RefNetGame()->GetPlayerPool()->GetLocalPlayer()->m_pPed;
	if (localPed)
	{
		Armour = localPed->GetArmour();
		Health = localPed->GetHealth();
		Ammo = localPed->GetCurrentWeaponAmmo();
		auto weapon = localPed->GetCurrentWeaponSlot();
		AmmoInClip = weapon->m_nAmmoInClip;
		currentWeapon = weapon->m_eWeaponType;

		float *r = (float*)0xB7CDB4;
		Stamina += floorf(*r / 31.47000244);
	}

	SetCartoonTheme();

	if (ImGui::Begin("HUD", (bool*)true, ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBackground) && SampHudMode != 0)
	{

		if (!sampapi::v037r5::RefScoreboard()->m_bIsEnabled && !GetAsyncKeyState(0x74))
		{
			auto pos = ImGui::GetWindowPos();
			ImGui::SetWindowPos("HUD", { (ImGui::GetIO().DisplaySize.x / 1.428f) + 80.f,(ImGui::GetIO().DisplaySize.y / 24) + 20.f });
			ImGui::SetWindowSize("HUD", {360,0});
			ImGui::TextColored(ImVec4(0, 255, 0, 255), "$%d", *currentMoney);
			ImGui::SameLine();
			ImGui::TextColored(ImVec4(24, 2, 12, 255), "Fps: %3.f", ImGui::GetIO().Framerate);
			ImGui::Separator();

			ImGui::BeginChild("##lay1", ImVec2(55.f, 0), ImGuiChildFlags_None);
			float childWidht = ImGui::GetWindowWidth();
			float childHeight = ImGui::GetWindowHeight();
			float posX = (childWidht - 50.f) * 0.5f;
			float posY = (childHeight - 50.f) * 0.5f;

			if (currentWeapon == eWeaponType::WEAPONTYPE_UNARMED)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->fist, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_AK47)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->Kalashnikov47, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_M4)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->M4, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_SAWNOFF)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->SawnNoff, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_DESERT_EAGLE)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->DesertEagle, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_MICRO_UZI)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->Uzi, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_SNIPERRIFLE)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->SniperRifle, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_PISTOL_SILENCED)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->Silenced_9mm, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_PISTOL)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->_9mm, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_SHOTGUN)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->Shotgun, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_SPAS12)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->CombatShotgun, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_TEC9)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->Tec9, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_COUNTRYRIFLE)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->CountryRifle, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else if (currentWeapon == eWeaponType::WEAPONTYPE_MP5)
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->Mp5, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
			}
			else
			{
				ImGui::SetCursorPos(ImVec2(posX, posY));
				ImGui::Image((PVOID)this->Unknown, ImVec2(50.f, 50.f));
				ImGui::SetWindowFontScale(0.6f);
		 	}

			// Hard Coded kkkkk
			if (currentWeapon == eWeaponType::WEAPONTYPE_UNARMED || currentWeapon == eWeaponType::WEAPONTYPE_FLOWERS || currentWeapon == eWeaponType::WEAPONTYPE_DILDO1
				|| currentWeapon == eWeaponType::WEAPONTYPE_DILDO2 || currentWeapon == eWeaponType::WEAPONTYPE_CANE || currentWeapon == eWeaponType::WEAPONTYPE_BASEBALLBAT
				|| currentWeapon == eWeaponType::WEAPONTYPE_BRASSKNUCKLE || currentWeapon == eWeaponType::WEAPONTYPE_CHAINSAW ||
				currentWeapon == eWeaponType::WEAPONTYPE_VIBE1 || currentWeapon == eWeaponType::WEAPONTYPE_VIBE2 ||
				currentWeapon == eWeaponType::WEAPONTYPE_KATANA || currentWeapon == eWeaponType::WEAPONTYPE_CAMERA)
			{
			}
			else
			{
				ImGui::SetCursorPos(ImVec2(posX, posY + 50.2f));
				ImGui::TextColored(ImVec4(255.f, 255.f, 255.f, 255.f), "%d/%d",  AmmoInClip, (Ammo - AmmoInClip));
			}




			ImGui::EndChild();

			ImGui::SameLine();

			ImGui::BeginChild("##lay2", ImVec2(0, 0), ImGuiChildFlags_None);
			ImGui::SetCursorPosY(21.f);
			ImGui::Image((PVOID)this->TextureArmor, ImVec2(18.f, 18.f));
			ImGui::SameLine();
			HealthBar(Armour, IM_COL32(255, 255, 255, 255));
			ImGui::Image((PVOID)this->TextureHealth, ImVec2(18.f, 18.f));
			ImGui::SameLine();
			HealthBar(Health, IM_COL32(255, 0, 0, 255));

			ImGui::Image((PVOID)this->TextureStamina, ImVec2(18.f, 18.f));
			ImGui::SameLine();
			HealthBar(Stamina, IM_COL32(0, 12, 255, 255));
			ImGui::EndChild();
			ImGui::End();
		}
	}
}

void Hud::SetRadarPosition(float x, float y)
{
	float* radar_x = (float*)std::malloc(sizeof(float));
	float* radar_y = (float*)std::malloc(sizeof(float));
	*radar_x = x;
	*radar_y = y;

	*(float**)0x58A79B = radar_x;
	*(float**)0x5834D4 = radar_x;
	*(float**)0x58A836 = radar_x;
	*(float**)0x58A8E9 = radar_x;
	*(float**)0x58A98A = radar_x;
	*(float**)0x58A469 = radar_x;
	*(float**)0x58A5E2 = radar_x;
	*(float**)0x58A6E6 = radar_x;
	*(float**)0x58A7C7 = radar_y;
	*(float**)0x58A868 = radar_y;
	*(float**)0x58A913 = radar_y;
	*(float**)0x58A9C7 = radar_y;
	*(float**)0x583500 = radar_y;
	*(float**)0x58A499 = radar_y;
	*(float**)0x58A60E = radar_y;
	*(float**)0x58A60E = radar_y;
}

void Hud::SetRadarSize(float size_x, float size_y)
{
	float* radar_x = (float*)std::malloc(sizeof(float));
	float* radar_y = (float*)std::malloc(sizeof(float));
	*radar_x = size_x;
	*radar_y = size_y;

	*(float**)0x5834C2 = radar_x;
	*(float**)0x58A449 = radar_x;
	*(float**)0x58A7E9 = radar_x;
	*(float**)0x58A840 = radar_x;
	*(float**)0x58A943 = radar_x;
	*(float**)0x58A99D = radar_x;
	*(float**)0x58A47D = radar_y;
	*(float**)0x58A632 = radar_y;
	*(float**)0x58A6AB = radar_y;
	*(float**)0x58A70E = radar_y;
	*(float**)0x58A801 = radar_y;
	*(float**)0x58A8AB = radar_y;
	*(float**)0x58A921 = radar_y;
	*(float**)0x58A9D5 = radar_y;
	*(float**)0x5834F6 = radar_y;
}

void Hud::SetRadarOpacity(int opacity)
{
	*(std::uint8_t*)0x58A789 = opacity * 2.55;
	*(std::uint8_t*)0x58A88F = opacity * 2.55;
	*(std::uint8_t*)0x58A8D9 = opacity * 2.55;
	*(std::uint8_t*)0x58A98F = opacity * 2.55;
}

void Hud::InitFonts(LPDIRECT3DDEVICE9 pDevice)
{
	if (this->oneTime == false)
	{
		D3DXCreateTextureFromFileInMemoryEx(pDevice, Fist,
			sizeof(Fist), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->fist);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, m4K,
			sizeof(m4K), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->M4);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, ak47k,
			sizeof(ak47k), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->Kalashnikov47);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, DesertEagleK,
			sizeof(DesertEagleK), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->DesertEagle);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, sawnoff,
			sizeof(sawnoff), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->SawnNoff);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, smgUzi,
			sizeof(smgUzi), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->Uzi);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, shotGunK,
			sizeof(shotGunK), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->Shotgun);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, SniperK,
			sizeof(SniperK), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->SniperRifle);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, mp5k,
			sizeof(mp5k), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->Mp5);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, _9mmK,
			sizeof(_9mmK), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->_9mm);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, sileced9mmK,
			sizeof(sileced9mmK), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->Silenced_9mm);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, combatShotgunK,
			sizeof(combatShotgunK), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->CombatShotgun);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, Tec9K,
			sizeof(Tec9K), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->Tec9);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, CountryRifleK,
			sizeof(CountryRifleK), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->CountryRifle);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, StarImage,
			sizeof(StarImage), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->Unknown);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, ArmorIcon,
			sizeof(ArmorIcon), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->TextureArmor);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, HealthIcon,
			sizeof(HealthIcon), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->TextureHealth);

		D3DXCreateTextureFromFileInMemoryEx(pDevice, staminaIcon,
			sizeof(staminaIcon), D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &this->TextureStamina);

		oneTime = true;
	}
}
