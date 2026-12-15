#pragma once

#include "Action.h"

class SwitchToPlayModeAction : public Action
{
	///// mfee4 parameters

public:
	SwitchToPlayModeAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~SwitchToPlayModeAction();
};
