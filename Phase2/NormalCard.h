#pragma once
#include "Card.h"

class NormalCard :	public Card
{

public:

	NormalCard(const CellPosition & pos);
	///TODO: decide the virtual function to override here (if any)

	///// GetCellColor bs: kol normal card leha inputs mo5tlfa f kol wa7da t3ml override lel Save w el Load lw7dha

	virtual	color GetCellColor(); // Returns the cell background color of the card type

	virtual ~NormalCard();
};

