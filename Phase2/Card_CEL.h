#pragma once

#include "NormalCard.h"

// [ Card_CEL ] Summary:
// Its Apply() Function: moves the player to a specific cell.
// Its Card Inputs: the destination cell (by a cell click in design mode)

class Card_CEL : public NormalCard
{
	CellPosition destination;	///// el cell ely hyro7laha

public:
	Card_CEL(const CellPosition & pos);

	virtual void ReadCardInputs(Grid * pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual Card* Clone() const;
	virtual void Save(ofstream &OutFile);
	virtual void Load(ifstream &Infile);
	virtual bool CanBePlacedAt(Grid * pGrid, const CellPosition & pos);	///// el destination msh nfs cell el card

	virtual ~Card_CEL();
};
