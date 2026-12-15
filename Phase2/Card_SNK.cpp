#include "Card_SNK.h"

Card_SNK::Card_SNK(const CellPosition & pos) : NormalCard(pos)
{
	cardCode = "SNK";
	rows = 1;
}

Card_SNK::~Card_SNK()
{
}

void Card_SNK::SetRows(int rows)
{
	if (rows <= 0) {
		validInputs = false;
		rows = 1;
	}
	this->rows = rows;
}

void Card_SNK::ReadCardInputs(Grid * pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_SNK: Enter its number of rows (> 0) ...");
	int r = pInput->GetInteger(pOutput);
	SetRows(r);

	pOutput->ClearStatusBar();

}

void Card_SNK::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">. Click to continue ...");

	CellPosition pos = pPlayer->GetCell()->GetCellPosition();
	int v = pos.VCell() + rows;
	if (v > NumVerticalCells - 1)
		v = NumVerticalCells - 1;	///// y2f 3nd awel row

	pPlayer->MoveTo(pGrid, CellPosition(v, pos.HCell()), false);

}

Card* Card_SNK::Clone() const
{
	return new Card_SNK(*this);
}

void Card_SNK::Save(ofstream &OutFile)
{
	Card::Save(OutFile);
	OutFile << " " << rows << endl;
}

void Card_SNK::Load(ifstream &Infile)
{
	int r;
	Infile >> r;
	SetRows(r);

}

bool Card_SNK::CanBePlacedAt(Grid * pGrid, const CellPosition & pos)
{
	if (!Card::CanBePlacedAt(pGrid, pos))
		return false;
	if (pos.VCell() == NumVerticalCells - 1)
		return false;
	return true;
}
