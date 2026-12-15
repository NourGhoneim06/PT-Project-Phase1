#pragma once

#include "Action.h"

class NewGameAction : public Action
{
	///// mfee4 parameters

public:
	NewGameAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~NewGameAction();
};
