#pragma once

#include "Action.h"

class MoveCardAction : public Action
{
	CellPosition destination;	///// el cell ely hyt7at feha

public:
	MoveCardAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~MoveCardAction();
};
