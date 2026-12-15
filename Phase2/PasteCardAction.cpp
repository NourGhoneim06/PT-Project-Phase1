#include "PasteCardAction.h"

#include "Grid.h"
#include "Card.h"

PasteCardAction::PasteCardAction(ApplicationManager *pApp) : Action(pApp)
{
}

void PasteCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage("Click on the cell to paste the card in ...");
	destination = pGrid->GetInput()->GetCellClicked();
	pOut->ClearStatusBar();
}

void PasteCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	if (pGrid->GetClipboard() == nullptr)
	{
		pGrid->PrintErrorMessage("Error: the clipboard is empty! Copy a card first. Click to continue ...");
		return;
	}

	ReadActionParameters();

	if (!destination.IsValidCell()) {
		pGrid->PrintErrorMessage("Error: you did not click on a cell! Click to continue ...");
		return;
	}
	if (pGrid->GetCardAt(destination) != nullptr)
	{
		pGrid->PrintErrorMessage("Error: this cell already has a card! Click to continue ...");
		return;
	}

	Card* c1 = pGrid->GetClipboard()->Clone();		///// el clipboard yfdl 3shan n3ml paste kaza mra
	c1->SetPosition(destination);

	if (!c1->CanBePlacedAt(pGrid, destination) || !c1->HasValidInputs()) {
		pGrid->PrintErrorMessage("Error: this card can not be pasted in this cell! Click to continue ...");
		delete c1;
		return;
	}

	if (!pGrid->AddCardToCell(c1))
	{
		pGrid->PrintErrorMessage("Error: the card can not be pasted! Click to continue ...");
		delete c1;
	}

}

PasteCardAction::~PasteCardAction()
{
}
