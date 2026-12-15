#include "Card_CEL.h"

Card_CEL::Card_CEL(const CellPosition & pos) : NormalCard(pos)
{
	cardCode = "CEL";
}

Card_CEL::~Card_CEL()
{
}

void Card_CEL::ReadCardInputs(Grid * pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_CEL: Click on the destination cell ...");
	destination = pInput->GetCellClicked();

	if (!destination.IsValidCell() || destination.GetCellNum() == position.GetCellNum())
		validInputs = false;		///// lazem cell valid w msh cell el card nfsaha

	pOutput->ClearStatusBar();
}

void Card_CEL::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Destination=" + to_string(destination.GetCellNum()) + ">. Click to continue ...");

	pPlayer->MoveTo(pGrid, destination, false);

}

Card* Card_CEL::Clone() const
{
	return new Card_CEL(*this);
}

void Card_CEL::Save(ofstream &OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << destination.GetCellNum() << endl;

}

void Card_CEL::Load(ifstream &Infile)
{
	int n;
	Infile >> n;
	destination = CellPosition(n);
	if (!destination.IsValidCell() || n == position.GetCellNum())
		validInputs = false;
}

bool Card_CEL::CanBePlacedAt(Grid * pGrid, const CellPosition & pos)
{
	if (!Card::CanBePlacedAt(pGrid, pos))
		return false;
	if (destination.IsValidCell() && destination.GetCellNum() == pos.GetCellNum()) {
		return false;
	}
	return true;

}
