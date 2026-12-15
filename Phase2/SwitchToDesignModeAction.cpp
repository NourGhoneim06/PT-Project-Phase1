#include "SwitchToDesignModeAction.h"

#include "Grid.h"

SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager *pApp) : Action(pApp)
{
}

void SwitchToDesignModeAction::ReadActionParameters()
{
}

void SwitchToDesignModeAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	UI.InterfaceMode = MODE_DESIGN;
	pGrid->GetOutput()->CreateDesignModeToolBar();

	pGrid->ResetAllPlayers();		///// el players yrg3o cell 1
	pGrid->SetCurrentPlayer(0);
	pGrid->SetEndGame(false);
	pGrid->GetOutput()->ClearStatusBar();

}

SwitchToDesignModeAction::~SwitchToDesignModeAction()
{
}
