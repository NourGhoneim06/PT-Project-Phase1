#include "Card_ROK.h"

Card_ROK::Card_ROK(const CellPosition & pos) : ChessCard(pos)
{
	cardCode = "ROK";
}

Card_ROK::~Card_ROK()
{
}

bool Card_ROK::IsInRange(const CellPosition & cell) const
{
	if (!cell.IsValidCell())
		return false;
	if (cell.VCell() == position.VCell() && cell.HCell() == position.HCell())
		return false;
	return cell.VCell() == position.VCell() || cell.HCell() == position.HCell();
}

void Card_ROK::ApplyEffect(Grid* pGrid, Player* pPlayer)
{
	if (!pGrid->AnyPlayerInRange(this))
	{
		pGrid->PrintErrorMessage("ROK: no players in the range. Click to continue ...");
		return;		///// mfee4 7d y5taro
	}

	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	while (true)
	{
		pOut->PrintMessage("ROK: Click on the cell of a player in the highlighted range to send him to cell 1 ...");
		CellPosition c1 = pIn->GetCellClicked();
		if (IsInRange(c1)) {
			Player* p1 = pGrid->GetPlayerInCell(c1, pPlayer);
			if (p1 != nullptr)
			{
				p1->MoveTo(pGrid, CellPosition(1), false);	///// cell 1 mn 8er ma ymot
				pOut->ClearStatusBar();
				return;
			}
		}
		///// click 3la cell fadya aw bra el range => mfee4 7aga , yst2na tany
	}

}

Card* Card_ROK::Clone() const
{
	return new Card_ROK(*this);
}
