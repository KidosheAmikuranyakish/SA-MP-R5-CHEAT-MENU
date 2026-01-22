#pragma once
#include "../game/sampinclude.h"
#include <string.h>
#include "../Config/Config.h"
#include "../Aim/Aiming.h"
class AutoPm
{
public: 
	AutoPm(){
		lastkeyTime = 0;
	}
	~AutoPm(){}
	void Update()
	{
		if (!sampapi::v037r5::RefInputBox()->m_bEnabled)
		{
			if (pConfig->auto_pm || pConfig->auto_paramedico)
			{
				ULONGLONG now = GetTickCount64();
				if (pConfig->auto_pm)
				{
					if (pAiming->playerID != -1)
					{
						if (!sampapi::v037r5::RefInputBox()->m_bEnabled)
						{
							if (GetAsyncKeyState(pConfig->abordar) & 0x8000)
							{
								if (now - lastkeyTime >= 2001)
								{
									lastkeyTime = now;
									command = "/abordagem " + std::to_string(pAiming->playerID);
									sampapi::v037r5::RefInputBox()->Send(command.c_str());
									command.clear();
								}
							}

							if (GetAsyncKeyState(pConfig->algemar) & 0x8000)
							{
								if (now - lastkeyTime >= 2001)
								{
									lastkeyTime = now;
									command = "/algemar " + std::to_string(pAiming->playerID);
									sampapi::v037r5::RefInputBox()->Send(command.c_str());
									command.clear();
								}
							}

							if (GetAsyncKeyState(pConfig->prender) & 0x8000)
							{
								if (now - lastkeyTime >= 2001)
								{
									lastkeyTime = now;
									command = "/prender " + std::to_string(pAiming->playerID);
									sampapi::v037r5::RefInputBox()->Send(command.c_str());
									command.clear();
								}
							}
						}
					}
				}

				if (pConfig->auto_paramedico)
				{
					if (pAiming->playerID != -1)
					{
						if (GetAsyncKeyState(pConfig->vender_vacina) & 0x8000)
						{
							if (now - lastkeyTime >= 2001)
							{
								lastkeyTime = now;
								command = "/VenderVacina " + std::to_string(pAiming->playerID) + std::string(" 1500");
								sampapi::v037r5::RefInputBox()->Send(command.c_str());
								command.clear();
							}
						}

						if (GetAsyncKeyState(pConfig->vender_cura) & 0x8000)
						{
							if (now - lastkeyTime >= 2001)
							{
								lastkeyTime = now;
								command = "/VenderCura " + std::to_string(pAiming->playerID) + std::string(" 2500");
								sampapi::v037r5::RefInputBox()->Send(command.c_str());
								command.clear();
							}
						}
					}
				}
			}
		}
	}
private:
	std::string command = "";
	ULONGLONG lastkeyTime;
};

extern AutoPm* pAutoPm;

