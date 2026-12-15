#pragma once

#include "NormalCard.h"

// [ Card_MOV ] Summary:
// Its Apply() Function: moves the player forward or backward by the number just rolled
//                       the card reached forward is applied, backward is NOT applied
// Its Card Inputs: Direction: forward or backward

class Card_MOV : public NormalCard
{
	bool forward;	///// true = forward , false = backward

public:
	Card_MOV(const CellPosition & pos);

	virtual void ReadCardInputs(Grid * pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual Card* Clone() const;
	virtual void Save(ofstream &OutFile);
	virtual void Load(ifstream &Infile);

	virtual ~Card_MOV();
};
