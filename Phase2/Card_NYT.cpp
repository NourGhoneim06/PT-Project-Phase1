#include "Card_NYT.h"

#include <cstdlib>

Card_NYT::Card_NYT(const CellPosition & pos) : ChessCard(pos)
{
	cardCode = "NYT";
}

Card_NYT::~Card_NYT()
{
}

bool Card_NYT::IsInRange(const CellPosition & cell) const
{
	if (!cell.IsValidCell())
		return false;
	int dv = abs(cell.VCell() - position.VCell());
	int dh = abs(cell.HCell() - position.HCell());
	return (dv == 2 && dh == 1) || (dv == 1 && dh == 2);	///// el L
}

void Card_NYT::ApplyEffect(Grid* pGrid, Player* pPlayer)
{
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	bool anyPlayer = pGrid->AnyPlayerInRange(this);

	for (int k = 1; k <= 2;k++)
	{
		Player* p1 = nullptr;
		while (true)
		{
			pOut->PrintMessage("NYT: Click " + to_string(k) + " of 2: click on a cell in the highlighted range ...");
			CellPosition c1 = pIn->GetCellClicked();
			if (!IsInRange(c1))
				continue;		///// bra el range => mfee4 7aga
			p1 = pGrid->GetPlayerInCell(c1, pPlayer);
			if (p1 != nullptr || !anyPlayer)
				break;		////// el cell el fadya tnf3 bs lw mfee4 7d f el range
		}

		if (p1 == nullptr)
			continue;	///// cell fadya

		while (true)
		{
			pOut->PrintMessage("NYT: give P" + to_string(p1->GetPlayerNum()) + " a life or health? (l / h) ...");
			string s = pIn->GetString(pOut);
			if (s == "l" || s == "L" || s == "life") {
				p1->SetLives(p1->GetLives() + 1);
				break;
			}
			if (s == "h" || s == "H" || s == "health")
			{
				p1->SetHealth(p1->GetHealth() + p1->GetHealth() * 25 / 100);	///// 25% mn el health bta3o
				break;
			}
		}
	}
	pOut->ClearStatusBar();

}

Card* Card_NYT::Clone() const
{
	return new Card_NYT(*this);
}
