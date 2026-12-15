#include "Card_BNS.h"

Card_BNS::Card_BNS(const CellPosition & pos) : NormalCard(pos)
{
	cardCode = "BNS";
	lives = true;
	amount = 0;
}

Card_BNS::~Card_BNS()
{
}

void Card_BNS::ReadCardInputs(Grid * pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_BNS: Enter the bonus type (lives / health) ...");
	string s = pInput->GetString(pOutput);
	for (int i = 0; i < (int)s.size();i++)
		s[i] = tolower(s[i]);

	if (s == "lives" || s == "life" || s == "l")
		lives = true;
	else if (s == "health" || s == "h")
		lives = false;
	else
	{
		validInputs = false;
		pOutput->ClearStatusBar();
		return;
	}

	if (lives)
		pOutput->PrintMessage("New Card_BNS: Enter the amount of lives (0 to 3) ...");
	else
		pOutput->PrintMessage("New Card_BNS: Enter the amount of health (0 to 100) ...");
	amount = pInput->GetInteger(pOutput);

	if (amount < 0 || (lives && amount > 3) || (!lives && amount > 100))
		validInputs = false;		///// el range: lives 0-3 , health 0-100

	pOutput->ClearStatusBar();

}

void Card_BNS::Apply(Grid* pGrid, Player* pPlayer)
{
	string type;
	if (lives) type = "lives";
	else type = "health";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", " + type + "=" + to_string(amount) + ">. Click to continue ...");

	if (lives)
		pPlayer->SetLives(pPlayer->GetLives() + amount);		///// el setter by2f 3nd 3
	else
		pPlayer->SetHealth(pPlayer->GetHealth() + amount);		////// el setter by2f 3nd 100

}

Card* Card_BNS::Clone() const
{
	return new Card_BNS(*this);
}

void Card_BNS::Save(ofstream &OutFile)
{
	Card::Save(OutFile);
	if (lives)
		OutFile << " lives " << amount << endl;
	else
		OutFile << " health " << amount << endl;

}

void Card_BNS::Load(ifstream &Infile)
{
	string s;
	Infile >> s >> amount;
	if (s == "lives")
		lives = true;
	else if (s == "health")
		lives = false;
	else
		validInputs = false;
	if (amount < 0 || (lives && amount > 3) || (!lives && amount > 100))
		validInputs = false;
}
