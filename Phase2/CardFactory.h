#pragma once

#include "Card.h"

///// el class da bs byt7awel el card code l object mn el no3 el sa7
////// (mostkhdm f el AddCardAction w el OpenGridAction 3shan el if-else tt3ml mra wa7da)

class CardFactory
{
public:
	static Card* CreateCard(string code, const CellPosition & pos);	///// btrg3 nullptr lw el code 8lt
};
