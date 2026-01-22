#pragma once

struct _menuFeaturesEnableYDisable
{
	
	//Menu
	bool isMenuOpen = false;

	//Visual
	bool espline = false;
	bool esphealth = false;
	bool esparmor = false;
	bool espposition = false;
	bool EspDistance = false;
	bool EspBox = false;
	bool EspInfo = false;
	bool EspSkeleton = false;
	float LineTrickness = 1.f;

	//Aim
	bool EnableSilent = false;
	float fov = 5.f;
	bool ignoreObjects = false;

	_menuFeaturesEnableYDisable() = default;
};