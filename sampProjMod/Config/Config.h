#pragma once
#include <filesystem>
#include <iostream>
#include <fstream>
#include "../game/sampinclude.h"
#include "../utils/nlohmann/json.hpp"

using json = nlohmann::json;


class Config
{
public:
	Config()
		
	{

		localName =  sampapi::v037r5::RefNetGame()->GetPlayerPool()
			->m_localInfo.m_szName.c_str();
		if (!std::filesystem::exists(std::filesystem::current_path().concat("\\basic_menu.json")))
		{
			Save();
		}
		else
		{
			std::ifstream config("basic_menu.json");
			if (config.is_open())
			{
				json cfg = json::parse(config);



				ToggleLine = cfg["ESP"]["ToggleLine"].get<bool>();
				ToggleBox = cfg["ESP"]["ToggleBox"].get<bool>();
				ToggleDistance = cfg["ESP"]["ToggleDistance"].get<bool>();
				ToggleSkeleton = cfg["ESP"]["ToggleSkeleton"].get<bool>();
				ToggshowleLabelPool = cfg["ESP"]["ToggshowleLabelPool"].get<bool>();
				ToggshowleObjectPool = cfg["ESP"]["ToggshowleObjectPool"].get<bool>();
				ToggleInformations = cfg["ESP"]["ToggleInformations"].get<bool>();
				LinePosition = cfg["ESP"]["LinePosition"].get<int>();
				EspFov = cfg["ESP"]["EspFov"].get<float>();
				trickness = cfg["ESP"]["trickness"].get<float>(); // i mean thickness hahahah

				//Aim - AimBot
				Radius = cfg["AIM"]["Radius"].get<float>();
				ToggleSilent = cfg["AIM"]["ToggleSilent"].get<bool>();
				IgnoreTeam = cfg["AIM"]["IgnoreTeam"].get<bool>();
				IgnoreEverything = cfg["AIM"]["IgnoreEverything"].get<bool>();
				NoRecoil = cfg["AIM"]["NoRecoil"].get<bool>();
				AimX = cfg["AIM"]["AimX"].get<float>();
				AimY = cfg["AIM"]["AimY"].get<float>();


				//AUTO_PM
				auto_pm = cfg["AUTO_POLICIAL"]["auto_pm"].get<bool>();
				abordar = cfg["AUTO_POLICIAL"]["abordar"].get<int>();
				algemar = cfg["AUTO_POLICIAL"]["algemar"].get<int>();
				prender = cfg["AUTO_POLICIAL"]["prender"].get<int>();



				//RADAR
				RadarSize_X = cfg["RADAR"]["RadarSize_X"].get<float>();
				RadarSize_Y = cfg["RADAR"]["RadarSize_Y"].get<float>();
				Radar_Opacity = cfg["RADAR"]["Radar_Opacity"].get<int>();
				RadarX = cfg["RADAR"]["RadarX"].get<float>();
				RadarY = cfg["RADAR"]["RadarY"].get<float>();


				// AIMBOT MESMO
				ToggleAimBot = cfg["AIM"]["ToggleAimBot"].get<bool>();
				ToggleLockY = cfg["AIM"]["ToggleLockY"].get<bool>();
				AimBotSmoothness = cfg["AIM"]["AimBotSmoothness"].get<float>();




				//AUTO_PM
				auto_paramedico = cfg["AUTO_PARAMEDICO"]["auto_paramedico"].get<bool>();
				vender_vacina = cfg["AUTO_PARAMEDICO"]["vender_vacina"].get<int>();
				vender_cura = cfg["AUTO_PARAMEDICO"]["vender_cura"].get<int>();

				std::cout << " Working Path: " << std::filesystem::current_path() << '\n' << '\n' << cfg.dump(4) << '\n';


				config.close();
			}
		}
	}
	~Config()
	{}



	void Save()
	{
		nlohmann::json base =
		{
			{"ESP",{
				{"ToggleLine",ToggleLine},
				{"ToggleBox",ToggleBox},
				{"ToggleDistance",ToggleDistance},
				{"ToggleSkeleton",ToggleSkeleton},
				{"ToggshowleLabelPool",ToggshowleLabelPool},
				{"ToggshowleObjectPool",ToggshowleObjectPool},
				{"ToggleInformations",ToggleInformations},
				{"LinePosition",LinePosition},
				{"EspFov",EspFov},
				{"trickness",trickness},
			}},
			{"AIM",{
				{"Radius",Radius},
				{"ToggleSilent",ToggleSilent},
				{"IgnoreTeam",IgnoreTeam},
				{"IgnoreEverything",IgnoreEverything},
				{"NoRecoil",NoRecoil},
				{"AimX",AimX},
				{"AimY",AimY},
				{"ToggleAimBot",ToggleAimBot},
				{"ToggleLockY",ToggleLockY},
				{"AimBotSmoothness",AimBotSmoothness},
			}},
			{"AUTO_POLICIAL",{
				{"auto_pm",auto_pm},
				{"abordar",abordar},
				{"algemar",algemar},
				{"prender",prender}
			}},
			{"AUTO_PARAMEDICO",{
				{"auto_paramedico",auto_paramedico},
				{"vender_vacina",vender_vacina},
				{"vender_cura",vender_cura},
			}},
			{"RADAR",{
				{"RadarSize_X",RadarSize_X},
				{"RadarSize_Y",RadarSize_Y},
				{"Radar_Opacity",Radar_Opacity},
				{"RadarX",RadarX},
				{"RadarY",RadarY},
			}},
		};


		std::ofstream config("basic_menu.json");
		config << std::setw(4) << base << std::endl;
		config.close();
	}


	std::string localName ="";




	//Visual - EXTRA SENSORY PERCEPTION
	bool ToggleLine = false;
	bool ToggleBox = false;
	bool ToggleDistance = false;
	bool ToggleSkeleton = false;
	bool ToggshowleLabelPool = false;
	bool ToggshowleObjectPool = false;
	bool ToggleInformations = false;
	int	 LinePosition = 0;
	float EspFov = 10.f;
	float trickness = 1.f;


	//Aim - AimBot
	float Radius = 10.f;
	int target_Bone = 8; // default pescoço
	bool IgnoreMax_Distance = false;
	bool ToggleSilent = false;
	float SilentAccuracy = 20.f;
	bool IgnoreTeam = false;
	bool IgnoreEverything = false;
	bool NoRecoil = false;
	bool Object_Mode = false;
	bool Lock_On = false;
	bool ToggleAimBot = false;
	bool IgnorarPoliciais = false;
	bool ToggleLockY = false;
	float AimBotSmoothness = 0.20f;



	float AimX = 0.00f;
	float AimY = 0.00;


	//AUTO_PM
	bool auto_pm = false;
	int abordar = 0x31;
	int algemar = 0x32;
	int prender = 0x33;

	//AUTO_PM
	bool auto_paramedico = false;
	int vender_vacina = 0x31;
	int vender_cura = 0x32;

	//
	unsigned int Uber_toId = -1;
	unsigned int Id_Reconnect = -1;

	bool canDraw = true;

	// Hud - Radar

	float RadarSize_X = 40.f;
	float RadarSize_Y = 38.f;
	int Radar_Opacity = 100; // default
	float RadarX = 0.f;
	float RadarY = 0.f;


	bool customObject = false;
	int obj_id = 17934;


	bool max_Stats = false;


	bool takeServerDown = false;



	nlohmann::json base;
};
extern Config* pConfig;

