#include "Card_QUN.h"

#include <cstdlib>

Card_QUN::Card_QUN(const CellPosition & pos) : ChessCard(pos)
{
	cardCode = "QUN";
}

Card_QUN::~Card_QUN()
{
}

bool Card_QUN::IsInRange(const CellPosition & cell) const
{
	if (!cell.IsValidCell())
		return false;
	int dv = abs(cell.VCell() - position.VCell());
	int dh = abs(cell.HCell() - position.HCell());
	if (dv == 0 && dh == 0)
		return false;
	return dv == 0 || dh == 0 || dv == dh;	///// row aw column aw diagonal
}

void Card_QUN::ApplyOnPlayer(Grid* pGrid, Player* pPlayer)
{
	pPlayer->SetHealth(pPlayer->GetHealth() - 25);
	if (pPlayer->GetHealth() <= 0) {
		pPlayer->Kill(pGrid);		///// el health wslt 0 => yetkatl
	}

}

Card* Card_QUN::Clone() const
{
	return new Card_QUN(*this);
}
