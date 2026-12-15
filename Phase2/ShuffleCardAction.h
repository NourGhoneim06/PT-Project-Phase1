#pragma once

#include "Action.h"

class ShuffleCardAction : public Action
{
	///// mfee4 parameters

public:
	ShuffleCardAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~ShuffleCardAction();
};
