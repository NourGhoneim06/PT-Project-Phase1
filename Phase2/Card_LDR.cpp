#include "Card_LDR.h"

Card_LDR::Card_LDR(const CellPosition & pos) : NormalCard(pos) // set the cell position of the card
{
	cardCode = "LDR"; // set the inherited cardCode data member
	rows = 1;	///// initialize
}

Card_LDR::~Card_LDR(void)
{
}

/////////ely defto gdeed
Card* Card_LDR::Clone() const
{
	return new Card_LDR(*this);	///// nos5a b nfs el rows w id gdeed
}

void Card_LDR::Save(ofstream &OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << rows << endl;
	
}

void Card_LDR::Load(ifstream &Infile)
{
	int r;
	Infile >> r;
	SetRows(r);

}
/////////////////////

void Card_LDR::SetRows(int rows)
{
	///TOODO: Make any needed validations (if any)
	if (rows <= 0) {
		validInputs = false;		///// el rows lazem > 0
		rows = 1;
	}
	this->rows = rows;
}

void Card_LDR::ReadCardInputs(Grid * pGrid)
{

	// == Here are some guideline steps (numbered below) (numbered below) to implement this function ==
	
	// 1- Get a Pointer to the Input / Output Interfaces from the Grid
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	// 2- Read an Integer from the user using the Input class and set the "rows" data member with it
	//    Don't forget to first print to a descriptive message
	
	pOutput->PrintMessage("New Card_LDR: Enter its number of rows ...");
	int r = pInput->GetInteger(pOutput);
	SetRows(r); // Use the setter to perform the validations

	// [ Note ]:
	// In Card_LDR, the only card input of Card_LDR is the number of "rows" for the player to move up
	// Card inputs are the inputs you need to take from the user in the time of adding the Card in the grid in "design mode"
	// to be able to perform its Apply() action later

	// 3- Clear the status bar

	pOutput->ClearStatusBar();

}

void Card_LDR::Apply(Grid* pGrid, Player* pPlayer)
{

	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- As written below the "Roll Dice" action in the document ==> Check the Project Document
	//    If he reaches a card, show “You have reached a card: <card type, card inputs>. Click to continue.”, wait for a click, then apply the card action.
	
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">" + ". Click to continue ...");


	// 2- Move the player up the number of "rows"
	///TODO: Complete the function as described in part 2
	
	CellPosition pos = pPlayer->GetCell()->GetCellPosition();
	int v = pos.VCell() - rows;
	if (v < 0)
		v = 0;		///// lw el rows aktr mn el grid y2f 3nd a5er row

	pPlayer->MoveTo(pGrid, CellPosition(v, pos.HCell()), false);

}

/////////ely defto gdeed
bool Card_LDR::CanBePlacedAt(Grid * pGrid, const CellPosition & pos)
{
	if (!Card::CanBePlacedAt(pGrid, pos))
		return false;
	if (pos.VCell() == 0)
		return false;		///// mamno3 f a5er row (el row ely fo2)
	return true;
}
/////////////////////
