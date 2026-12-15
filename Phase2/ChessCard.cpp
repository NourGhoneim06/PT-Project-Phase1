#include "ChessCard.h"


ChessCard::ChessCard(const CellPosition & pos) : Card(pos)
{
}


ChessCard::~ChessCard()
{
}

color ChessCard::GetCellColor()
{
	return UI.CellColor_HasChessCard;
}

/////////ely defto gdeed
void ChessCard::Save(ofstream &OutFile)
{
	Card::Save(OutFile);
	OutFile << endl;

}

void ChessCard::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ">. Click to continue ...");

	pGrid->HighlightRange(this, true);		///// el range kolo yban
	ApplyEffect(pGrid, pPlayer);			///// virtual
	pGrid->HighlightRange(this, false);

}

void ChessCard::ApplyEffect(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage(cardCode + ": the range is highlighted. Click to apply ...");
	pGrid->ApplyToPlayersInRange(this);

}

void ChessCard::ApplyOnPlayer(Grid* pGrid, Player* pPlayer)
{
	///// fadya: ROK w NYT msh bystkhdmoha
}
/////////////////////
