#pragma once

#include "Action.h"

class CopyCardAction : public Action
{
	///// mfee4 parameters

public:
	CopyCardAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~CopyCardAction();
};
