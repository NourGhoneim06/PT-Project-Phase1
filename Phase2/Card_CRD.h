#pragma once

#include "NormalCard.h"

// [ Card_CRD ] Summary:
// Its Apply() Function: moves the player to the next or previous existing card (if any)
//                       the next card is applied, the previous card is NOT applied
// Its Card Inputs: Direction: next or previous

class Card_CRD : public NormalCard
{
	bool next;	///// true = next , false = previous

public:
	Card_CRD(const CellPosition & pos);

	virtual void ReadCardInputs(Grid * pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual Card* Clone() const;
	virtual void Save(ofstream &OutFile);
	virtual void Load(ifstream &Infile);

	virtual ~Card_CRD();
};
