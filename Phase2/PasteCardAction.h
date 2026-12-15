#pragma once

#include "Action.h"

class PasteCardAction : public Action
{
	CellPosition destination;	///// el cell ely hyt7at feha

public:
	PasteCardAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~PasteCardAction();
};
