#include "CopyCardAction.h"

#include "Grid.h"
#include "Card.h"

CopyCardAction::CopyCardAction(ApplicationManager *pApp) : Action(pApp)
{
}

void CopyCardAction::ReadActionParameters()
{
	///// el card ely et3mlha select bs
}

void CopyCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Card* c1 = pGrid->GetSelectedCard();

	if (c1 == nullptr) {
		pGrid->PrintErrorMessage("Error: no card is selected! Select a card first. Click to continue ...");
		return;
	}

	pGrid->SetClipboard(c1->Clone());		///// nos5a mn nfs el no3 (virtual)
	pGrid->PrintErrorMessage("Card copied to the clipboard. Click to continue ...");

}

CopyCardAction::~CopyCardAction()
{
}
