#pragma once

#include "Action.h"

class InputDiceValueAction : public Action
{
	int diceNumber;		///// el rakam ely el user da5alo (1 l 6)

public:
	InputDiceValueAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~InputDiceValueAction();
};
