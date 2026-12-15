#pragma once

#include "Action.h"

class SwitchToDesignModeAction : public Action
{
	///// mfee4 parameters

public:
	SwitchToDesignModeAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~SwitchToDesignModeAction();
};
