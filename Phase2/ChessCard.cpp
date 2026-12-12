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
/////////////////////
