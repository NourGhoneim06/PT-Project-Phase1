#include "SelectCardAction.h"

#include "Grid.h"
#include "Card.h"

SelectCardAction::SelectCardAction(ApplicationManager *pApp) : Action(pApp)
{
	quit = false;
}

void SelectCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage("Click on a card cell to select it (or press 'q' to quit) ...");
	while (true)
	{
		if (!pIn->GetCellClickedOrQuit(cardPosition)) {
			quit = true;
			break;
		}
		if (pGrid->GetCardAt(cardPosition) != nullptr)
			break;		///// l2ena card
		pOut->PrintMessage("This cell has no card! Click on a card cell (or press 'q' to quit) ...");	///// ys2l tany
	}
	pOut->ClearStatusBar();

}

void SelectCardAction::Execute()
{
	ReadActionParameters();

	if (quit)
		return;

	Grid* pGrid = pManager->GetGrid();

	Card* old = pGrid->GetSelectedCard();
	if (old != nullptr)
		pGrid->SetCellHighlight(old->GetPosition(), false);	///// el 2deem mbe2ash selected

	Card* c1 = pGrid->GetCardAt(cardPosition);
	pGrid->SetSelectedCard(c1);
	pGrid->SetCellHighlight(cardPosition, true);

}

SelectCardAction::~SelectCardAction()
{
}
