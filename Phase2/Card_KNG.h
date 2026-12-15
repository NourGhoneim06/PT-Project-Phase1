#pragma once

#include "ChessCard.h"

// [ Card_KNG ] Summary:
// Its Apply() Function: kills all players in the card range
// Card range: all cells adjacent to the card's cell in eight directions
// Constraint: the grid can not have more than two kings

class Card_KNG : public ChessCard
{

public:
	Card_KNG(const CellPosition & pos);

	virtual bool IsInRange(const CellPosition & cell) const;

	virtual void ApplyOnPlayer(Grid* pGrid, Player* pPlayer);

	virtual Card* Clone() const;
	virtual bool CanBePlacedAt(Grid * pGrid, const CellPosition & pos);	///// max 2 kings

	virtual ~Card_KNG();
};
