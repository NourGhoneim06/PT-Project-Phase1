#include "Card_CRD.h"

Card_CRD::Card_CRD(const CellPosition & pos) : NormalCard(pos)
{
	cardCode = "CRD";
	next = true;
}

Card_CRD::~Card_CRD()
{
}

void Card_CRD::ReadCardInputs(Grid * pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_CRD: Enter the direction (next / previous) ...");
	string s = pInput->GetString(pOutput);
	for (int i = 0; i < (int)s.size();i++)
		s[i] = tolower(s[i]);

	if (s == "next" || s == "n")
		next = true;
	else if (s == "previous" || s == "prev" || s == "p")
		next = false;
	else
		validInputs = false;	///// ay 7aga tanya 8lt

	pOutput->ClearStatusBar();
}

void Card_CRD::Apply(Grid* pGrid, Player* pPlayer)
{
	string dir;
	if (next) dir = "next";
	else dir = "previous";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + dir + ">. Click to continue ...");

	Card* c1;
	if (next)
		c1 = pGrid->GetNextCard(position);
	else
		c1 = pGrid->GetPrevCard(position);

	if (c1 == nullptr) {
		pGrid->PrintErrorMessage("No " + dir + " card exists, nothing happens. Click to continue ...");
		return;
	}

	pPlayer->MoveTo(pGrid, c1->GetPosition(), next);	///// el next card bt3ml apply , el previous la (3shan mfee4 cycle)

}

Card* Card_CRD::Clone() const
{
	return new Card_CRD(*this);
}

void Card_CRD::Save(ofstream &OutFile)
{
	Card::Save(OutFile);
	if (next)
		OutFile << " next" << endl;
	else
		OutFile << " previous" << endl;
}

void Card_CRD::Load(ifstream &Infile)
{
	string s;
	Infile >> s;
	if (s == "next")
		next = true;
	else if (s == "previous")
		next = false;
	else
		validInputs = false;

}
