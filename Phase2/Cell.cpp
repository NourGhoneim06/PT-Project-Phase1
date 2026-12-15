#include "Cell.h"

#include "Grid.h"
#include "Card.h"
#include "Player.h"

Cell::Cell(const CellPosition & pos) : position(pos)
{
	// initializes the data members (position & pCard)
	pCard = NULL;
	highlighted = false;	///// kan msh mt3mlo initialize
}

Cell::Cell(int v, int h) : position(v, h)
{
	// initializes the data members (position & pCard)
	pCard = NULL;
	highlighted = false;
}

/////////ely defto gdeed
void Cell::SetHighlighted(bool highlighted)
{
	this->highlighted = highlighted;
}

bool Cell::IsHighlighted() const
{
	return highlighted;

}
/////////////////////


// ======= Setters and Getters Functions ======= 


CellPosition Cell::GetCellPosition() const
{
	return position;
}

bool Cell::SetCard(Card * pGObj)
{
	if (pCard != NULL && pGObj != NULL) // already contains one
		return false; // do NOT add it and return false
	///// SetCard(NULL) lazem tsht8l 3shan el delete w el move w el open ysheelo el card mn el cell

	pCard = pGObj;
	return true;
}

Card * Cell::GetCard() const
{
	return pCard;
}


// ======= Drawing Functions ======= 

void Cell::Draw(Output* pOutput) const
{
	// Checks if there is a Card on the cell
	if (GetCard()) // Means if not NULL
		pCard->Draw(pOutput, highlighted); // Draw the cell with a card then

	else // If Card pointer is NULL (no card)
		pOutput->DrawCell(position, "", highlighted); // draw empty cell (no card -1)
}

