#pragma once

#include "Action.h"

class SelectCardAction : public Action
{
	CellPosition cardPosition;	///// el cell ely et3mlha click
	bool quit;					////// lw das q

public:
	SelectCardAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~SelectCardAction();
};
