#pragma once
//Normal Includes
#include <iostream>
#include <Windows.h>
#include <d3d9.h>
#include <d3dx9.h>
#include "utils/openconsole.hpp"
#include "Hook.h"
#include "game/sampinclude.h"
#include "Config/Config.h"
#include "Esp/CEsp.h"
#include "Raknet/RakClient.h"
#include "Raknet/RakHook.h"
#include "Aim/Aiming.h"
#include "Custom_Hud/CustomChat.h"
#include "utils/nlohmann/json.hpp"
#include "Custom_Hud/Hud.h"
#include <cstdlib> 
#include <ctime> 
#include <CPed.h>

//Dynamic Libraries
#pragma comment (lib,"d3d9.lib")   
#pragma comment (lib,"d3dx9.lib")   
#pragma comment(lib, "comctl32.lib") 
#pragma comment (lib,"lib.X86//detours.lib") 


//macros

#include "Macros/AutoPm.h"


