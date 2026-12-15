#include "Card_DIC.h"

#include <time.h>

Card_DIC::Card_DIC(const CellPosition & pos) : NormalCard(pos)
{
	cardCode = "DIC";
	extraRoll = true;
}

Card_DIC::~Card_DIC()
{
}

void Card_DIC::ReadCardInputs(Grid * pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_DIC: Enter the action (extra = extra roll / skip = skip next roll) ...");
	string s = pInput->GetString(pOutput);
	for (int i = 0; i < (int)s.size();i++)
		s[i] = tolower(s[i]);

	if (s == "extra" || s == "e")
		extraRoll = true;
	else if (s == "skip" || s == "s")
		extraRoll = false;
	else
		validInputs = false;

	pOutput->ClearStatusBar();
}

void Card_DIC::Apply(Grid* pGrid, Player* pPlayer)
{
	string act;
	if (extraRoll) act = "extra roll";
	else act = "skip next roll";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Action=" + act + ">. Click to continue ...");

	if (extraRoll)
	{
		srand((int)time(NULL) + pPlayer->GetPlayerNum());
		int dice = 1 + rand() % 6;
		pGrid->PrintErrorMessage("Extra roll: Dice Value = " + to_string(dice) + ". Click to continue ...");
		pPlayer->Move(pGrid, dice);		///// roll zyada delwa2ty
	}
	else {
		pPlayer->SetSkipNextTurn(true);	////// el door el gay ytl3
	}

}

Card* Card_DIC::Clone() const
{
	return new Card_DIC(*this);
}

void Card_DIC::Save(ofstream &OutFile)
{
	Card::Save(OutFile);
	if (extraRoll)
		OutFile << " extra" << endl;
	else
		OutFile << " skip" << endl;
}

void Card_DIC::Load(ifstream &Infile)
{
	string s;
	Infile >> s;
	if (s == "extra")
		extraRoll = true;
	else if (s == "skip")
		extraRoll = false;
	else
		validInputs = false;

}
