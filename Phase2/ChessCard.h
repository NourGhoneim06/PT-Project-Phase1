#pragma once
#include "Card.h"

class ChessCard : public Card
{

public:

	ChessCard(const CellPosition & pos);



	// ============ Virtual Functions ============

	virtual	color GetCellColor(); // Returns the cell background color of the card type
	///TODO: decide the parent virtual functions to override here (if any)

	/////////ely defto gdeed
	virtual void Save(ofstream &OutFile);	///// el chess cards mlhash inputs f btsave el gz2 el moshtrk w endl bs

	virtual bool IsInRange(const CellPosition & cell) const = 0;	///// kol chess card t2ol el cell de f el range bta3ha wala la
																	////// (mn 8er el cell bta3t el card nfsaha)

	virtual void Apply(Grid* pGrid, Player* pPlayer);	///// el moshtrk: highlight el range w tstna click w ApplyEffect w tsheel el highlight

	virtual void ApplyEffect(Grid* pGrid, Player* pPlayer);	 ///// el asly: tndh ApplyOnPlayer 3la kol player f el range
															 ////// ROK w NYT by3mlo override 3shan fihom clicks

	virtual void ApplyOnPlayer(Grid* pGrid, Player* pPlayer);	///// asr el card 3la player wa7ed f el range (KNG, QUN)

	/////////////////////

	///TODO: Add the NEW VIRTUAL FUNCTIONS needed for Chess Cards 
	virtual ~ChessCard();
};
