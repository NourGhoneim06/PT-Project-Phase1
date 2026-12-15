#include "Card_KNG.h"

#include <cstdlib>

Card_KNG::Card_KNG(const CellPosition & pos) : ChessCard(pos)
{
	cardCode = "KNG";
}

Card_KNG::~Card_KNG()
{
}

bool Card_KNG::IsInRange(const CellPosition & cell) const
{
	if (!cell.IsValidCell())
		return false;
	int dv = abs(cell.VCell() - position.VCell());
	int dh = abs(cell.HCell() - position.HCell());
	if (dv == 0 && dh == 0)
		return false;		///// msh cell el card nfsaha
	return dv <= 1 && dh <= 1;
}

void Card_KNG::ApplyOnPlayer(Grid* pGrid, Player* pPlayer)
{
	pPlayer->Kill(pGrid);
}

Card* Card_KNG::Clone() const
{
	return new Card_KNG(*this);
}

bool Card_KNG::CanBePlacedAt(Grid * pGrid, const CellPosition & pos)
{
	if (!Card::CanBePlacedAt(pGrid, pos))
		return false;
	if (pGrid->CountCardsOfCode("KNG") >= 2)
		return false;		///// fe 2 kings 5las
	return true;

}
