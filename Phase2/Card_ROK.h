#pragma once

#include "ChessCard.h"

// [ Card_ROK ] Summary:
// Its Apply() Function: sends one player in the card range back to cell 1 without killing him
//                       the stepping player chooses him by clicking his cell in the highlighted range
// Card range: all cells in the same row and column

class Card_ROK : public ChessCard
{

public:
	Card_ROK(const CellPosition & pos);

	virtual bool IsInRange(const CellPosition & cell) const;

	virtual void ApplyEffect(Grid* pGrid, Player* pPlayer);	///// fiha click

	virtual Card* Clone() const;

	virtual ~Card_ROK();
};
