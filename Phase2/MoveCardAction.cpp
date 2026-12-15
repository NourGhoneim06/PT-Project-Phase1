#include "MoveCardAction.h"

#include "Grid.h"
#include "Card.h"

MoveCardAction::MoveCardAction(ApplicationManager *pApp) : Action(pApp)
{
}

void MoveCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage("Click on the new cell of the selected card ...");
	destination = pGrid->GetInput()->GetCellClicked();
	pOut->ClearStatusBar();

}

void MoveCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Card* c1 = pGrid->GetSelectedCard();

	if (c1 == nullptr) {
		pGrid->PrintErrorMessage("Error: no card is selected! Select a card first. Click to continue ...");
		return;
	}

	ReadActionParameters();

	if (!destination.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: you did not click on a cell! Click to continue ...");
		return;
	}
	if (pGrid->GetCardAt(destination) != nullptr) {
		pGrid->PrintErrorMessage("Error: this cell already has a card! Click to continue ...");
		return;
	}

	CellPosition old = c1->GetPosition();
	pGrid->RemoveCardFromCell(old);		///// nsheelha el awel 3shan el KNG count

	if (!c1->CanBePlacedAt(pGrid, destination))
	{
		pGrid->AddCardToCell(c1);		////// trg3 mkanha
		pGrid->PrintErrorMessage("Error: the card can not be moved to this cell! Click to continue ...");
		return;
	}

	pGrid->SetCellHighlight(old, false);
	c1->SetPosition(destination);
	pGrid->AddCardToCell(c1);
	pGrid->SetCellHighlight(destination, true);	///// lsa selected

}

MoveCardAction::~MoveCardAction()
{
}
