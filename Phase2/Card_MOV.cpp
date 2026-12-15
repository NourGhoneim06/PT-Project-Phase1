#include "Card_MOV.h"

Card_MOV::Card_MOV(const CellPosition & pos) : NormalCard(pos)
{
	cardCode = "MOV";
	forward = true;
}

Card_MOV::~Card_MOV()
{
}

void Card_MOV::ReadCardInputs(Grid * pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_MOV: Enter the direction (forward / backward) ...");
	string s = pInput->GetString(pOutput);
	for (int i = 0; i < (int)s.size();i++)
		s[i] = tolower(s[i]);

	if (s == "forward" || s == "f")
		forward = true;
	else if (s == "backward" || s == "b")
		forward = false;
	else
		validInputs = false;

	pOutput->ClearStatusBar();

}

void Card_MOV::Apply(Grid* pGrid, Player* pPlayer)
{
	string dir;
	if (forward) dir = "forward";
	else dir = "backward";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + dir + ">. Click to continue ...");

	int dice = pPlayer->GetJustRolledDiceNum();

	if (forward) {
		pPlayer->Move(pGrid, dice);		///// nfs el roll tany: Move btt3aml m3 el 100 w bt3ml apply lel card
	}
	else
	{
		int n = pPlayer->GetCell()->GetCellPosition().GetCellNum() - dice;
		if (n < 1)
			n = 1;
		pPlayer->MoveTo(pGrid, CellPosition(n), false);		////// backward msh bt3ml apply
	}

}

Card* Card_MOV::Clone() const
{
	return new Card_MOV(*this);
}

void Card_MOV::Save(ofstream &OutFile)
{
	Card::Save(OutFile);
	if (forward)
		OutFile << " forward" << endl;
	else
		OutFile << " backward" << endl;

}

void Card_MOV::Load(ifstream &Infile)
{
	string s;
	Infile >> s;
	if (s == "forward")
		forward = true;
	else if (s == "backward")
		forward = false;
	else
		validInputs = false;
}
