#include "SwitchToPlayModeAction.h"

#include "Grid.h"
#include "Card.h"

SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager *pApp) : Action(pApp)
{
}

void SwitchToPlayModeAction::ReadActionParameters()
{
}

void SwitchToPlayModeAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	Card* c1 = pGrid->GetSelectedCard();
	if (c1 != nullptr) {
		pGrid->SetCellHighlight(c1->GetPosition(), false);
		pGrid->SetSelectedCard(nullptr);		///// el select lel design bs
	}

	UI.InterfaceMode = MODE_PLAY;
	pGrid->GetOutput()->CreatePlayModeToolBar();

	pGrid->ResetAllPlayers();		///// game gdeda
	pGrid->SetCurrentPlayer(0);
	pGrid->SetEndGame(false);
	pGrid->DrawCellsAndPlayers();
	pGrid->GetOutput()->ClearStatusBar();

}

SwitchToPlayModeAction::~SwitchToPlayModeAction()
{
}
