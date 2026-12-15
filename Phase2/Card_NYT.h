#pragma once

#include "ChessCard.h"

// [ Card_NYT ] Summary:
// Its Apply() Function: the stepping player clicks two cells in the card range (the same cell can be clicked twice)
//                       for each click, the player on that cell gets an extra life or a health increment of 25% of his current health
//                       an empty cell can be clicked only if no cell in the range contains a player
// Card range: all cells at the end of an "L" shape (at most 8 cells)

class Card_NYT : public ChessCard
{

public:
	Card_NYT(const CellPosition & pos);

	virtual bool IsInRange(const CellPosition & cell) const;

	virtual void ApplyEffect(Grid* pGrid, Player* pPlayer);	///// fiha 2 clicks

	virtual Card* Clone() const;

	virtual ~Card_NYT();
};
