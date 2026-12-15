#pragma once

#include "NormalCard.h"

// [ Card_BNS ] Summary:
// Its Apply() Function: gives the player extra lives or extra health
// Its Card Inputs: Action: lives or health , Amount: lives 0 to 3 , health 0 to 100

class Card_BNS : public NormalCard
{
	bool lives;		///// true = lives , false = health
	int amount;

public:
	Card_BNS(const CellPosition & pos);

	virtual void ReadCardInputs(Grid * pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual Card* Clone() const;
	virtual void Save(ofstream &OutFile);
	virtual void Load(ifstream &Infile);

	virtual ~Card_BNS();
};
