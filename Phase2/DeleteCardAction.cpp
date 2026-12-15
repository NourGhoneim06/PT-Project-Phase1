#include "DeleteCardAction.h"

#include "Grid.h"
#include "Card.h"

DeleteCardAction::DeleteCardAction(ApplicationManager *pApp) : Action(pApp)
{
}

void DeleteCardAction::ReadActionParameters()
{
	///// el card ely et3mlha select
}

void DeleteCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Card* c1 = pGrid->GetSelectedCard();

	if (c1 == nullptr)
	{
		pGrid->PrintErrorMessage("Error: no card is selected! Select a card first. Click to continue ...");
		return;
	}

	CellPosition pos = c1->GetPosition();
	pGrid->SetCellHighlight(pos, false);
	pGrid->RemoveCardFromCell(pos);
	pGrid->SetSelectedCard(nullptr);
	delete c1;		///// mn el memory kman

}

DeleteCardAction::~DeleteCardAction()
{
}
