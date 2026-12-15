#pragma once

#include "ChessCard.h"

// [ Card_QUN ] Summary:
// Its Apply() Function: decrements the health of each player in the card range by 25
// Card range: all cells in the same row, column, and both diagonals to any distance

class Card_QUN : public ChessCard
{

public:
	Card_QUN(const CellPosition & pos);

	virtual bool IsInRange(const CellPosition & cell) const;

	virtual void ApplyOnPlayer(Grid* pGrid, Player* pPlayer);

	virtual Card* Clone() const;

	virtual ~Card_QUN();
};
