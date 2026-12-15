#pragma once

#include "NormalCard.h"

// [ Card_DIC ] Summary:
// Its Apply() Function: gives the player one extra dice roll now, or prevents him from rolling on his next turn
// Its Card Inputs: Action: extra roll or skip next roll

class Card_DIC : public NormalCard
{
	bool extraRoll;		///// true = extra roll , false = skip next roll

public:
	Card_DIC(const CellPosition & pos);

	virtual void ReadCardInputs(Grid * pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual Card* Clone() const;
	virtual void Save(ofstream &OutFile);
	virtual void Load(ifstream &Infile);

	virtual ~Card_DIC();
};
