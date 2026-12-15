#include "ShuffleCardAction.h"

#include "Grid.h"
#include "Card.h"

#include <time.h>

ShuffleCardAction::ShuffleCardAction(ApplicationManager *pApp) : Action(pApp)
{
}

void ShuffleCardAction::ReadActionParameters()
{
	///// mfee4 7aga mn el user
}

void ShuffleCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Card* c1 = pGrid->GetSelectedCard();

	if (c1 == nullptr)
	{
		pGrid->PrintErrorMessage("Error: no card is selected! Select a card first. Click to continue ...");
		return;
	}

	CellPosition old = c1->GetPosition();
	pGrid->RemoveCardFromCell(old);

	srand((int)time(NULL));
	CellPosition pos;
	bool found = false;
	for (int i = 0; i < 1000;i++)		///// 1000 mohawla kfaya (3shan lw el grid malyan mn8er loop la nhaya)
	{
		pos = CellPosition(2 + rand() % 97);	///// mn 2 l 98
		if (pos.GetCellNum() != old.GetCellNum() && pGrid->GetCardAt(pos) == nullptr && c1->CanBePlacedAt(pGrid, pos)) {
			found = true;
			break;
		}
	}

	if (!found) {
		pGrid->AddCardToCell(c1);
		pGrid->PrintErrorMessage("Error: no empty valid cell found for this card! Click to continue ...");
		return;
	}

	pGrid->SetCellHighlight(old, false);
	c1->SetPosition(pos);
	pGrid->AddCardToCell(c1);
	pGrid->SetCellHighlight(pos, true);

}

ShuffleCardAction::~ShuffleCardAction()
{
}
