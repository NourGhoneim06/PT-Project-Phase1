#pragma once
#include "Card.h"

class ChessCard : public Card
{

public:

	ChessCard(const CellPosition & pos);



	// ============ Virtual Functions ============

	virtual	color GetCellColor(); // Returns the cell background color of the card type

	/////////ely defto gdeed
	virtual void Save(ofstream &OutFile);	///// el chess cards mlhash inputs f btsave el gz2 el moshtrk w endl bs

	virtual bool IsInRange(const CellPosition & cell) const = 0;	///// kol chess card t2ol el cell de f el range bta3ha wala la
																	////// (mn 8er el cell bta3t el card nfsaha)
	/////////////////////

	virtual ~ChessCard();
};
