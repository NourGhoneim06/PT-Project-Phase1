#include "AddCardAction.h"

#include "Input.h"
#include "Output.h"
#include "Card_LDR.h"
#include "CardFactory.h"

AddCardAction::AddCardAction(ApplicationManager *pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

AddCardAction::~AddCardAction()
{
}

void AddCardAction::ReadActionParameters()
{
	///TODO: Make the needed validations on the read inputs below
	// 1- Get a Pointer to the Input / Output Interfaces
	Input * pInput = pManager->GetGrid()->GetInput();
	Output * pOutput = pManager->GetGrid()->GetOutput();

	// 2- Read the "cardCode" parameter and set its data member
	pOutput->PrintMessage("Enter the card code (LDR, SNK, CEL, CRD, MOV, DIC, BNS, KNG, QUN, ROK, NYT): ");
	cardCode = pInput->GetString(pOutput); // Sets the cardCode data member with the entered

	/////////ely defto gdeed
	for (int i = 0; i < (int)cardCode.size();i++)
		cardCode[i] = toupper(cardCode[i]);		///// ldr = LDR
	/////////////////////

	if (cardCode == "")
		return;		///// das escape

	// 3- Read the "cardPosition" parameter (its cell position) and set its data member
	pOutput->PrintMessage("Click on card cell: ");
	cardPosition = pInput->GetCellClicked(); // Sets the cardPosition data member with the entered

	pOutput->ClearStatusBar();

	// Note: Reading the [ card inputs ] of this card type
	//       will be done in Execute() after dynamically allocating the card-type object

}

void AddCardAction::Execute()
{
	///TODO: Make the needed validations on the read inputs below
	// 1- The first line of any Action Execution is to read its parameter first to set data members
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();

	/////////ely defto gdeed
	if (cardCode == "") {
		pGrid->GetOutput()->ClearStatusBar();
		return;
	}
	/////////////////////

	// 2- If condition on the "cardCode" and create the appropriate card object type

	Card * pCard = CardFactory::CreateCard(cardCode, cardPosition); // will point to the card object type

	/////////ely defto gdeed
	if (pCard == nullptr)
	{
		pGrid->PrintErrorMessage("Error: invalid card code! Click to continue ...");
		return;
	}

	if (!cardPosition.IsValidCell()) {
		pGrid->PrintErrorMessage("Error: you did not click on a cell! Click to continue ...");
		delete pCard;
		return;
	}

	if (pGrid->GetCardAt(cardPosition) != nullptr)
	{
		pGrid->PrintErrorMessage("Error: this cell already has a card! Click to continue ...");
		delete pCard;
		return;
	}

	if (!pCard->CanBePlacedAt(pGrid, cardPosition)) {
		pGrid->PrintErrorMessage("Error: this card can not be added in this cell! Click to continue ...");
		delete pCard;
		return;		///// cell 1 aw 99 aw shroot el card nfsaha
	}
	/////////////////////

	///TODO: Add the remaining else-if-condition cases of other card types
	// 3- If pCard is correctly set in the if-condition case (i.e. if pCard is pointing to an object -- NOT NULL)
	if (pCard)
	{
		// B- Make the "pCard" reads its own card inputs: ReadCardInputs(),
		//    It is virtual and depends on the card type
		pCard->ReadCardInputs(pGrid); // This function also sets the data members of the card

		/////////ely defto gdeed
		if (!pCard->HasValidInputs())
		{
			pGrid->PrintErrorMessage("Error: invalid card inputs! The card is not added. Click to continue ...");
			delete pCard;
			return;
		}
		/////////////////////

		// C- Add the card object to its Cell
		bool added = pGrid->AddCardToCell(pCard);

		// D- if the Card cannot be added in the Cell, Print the appropriate error message on statusbar
		if (!added)
		{
			// Print an appropriate message
			pGrid->PrintErrorMessage("Error: The card cannot be added to the cell! Click to continue ...");
			delete pCard;	///// msh hntms7 mn el memory 8er kda
		}

	}

	// Here, the card is created and added to its Cell, so we finished executing the AddCardAction

}
