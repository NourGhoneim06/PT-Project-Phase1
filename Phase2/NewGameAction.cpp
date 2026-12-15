#include "NewGameAction.h"

#include "Grid.h"

NewGameAction::NewGameAction(ApplicationManager *pApp) : Action(pApp)
{
}

void NewGameAction::ReadActionParameters()
{
}

void NewGameAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	pGrid->ResetAllPlayers();		///// kolohom cell 1 w 3 lives w 100 health
	pGrid->SetCurrentPlayer(0);
	pGrid->SetEndGame(false);
	pGrid->GetOutput()->ClearStatusBar();

}

NewGameAction::~NewGameAction()
{
}
