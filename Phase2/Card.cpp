#include "Card.h"

int Card::lastID = 0;	///// el static lazem yt3rf mra wa7da fel cpp

Card::Card(const CellPosition & pos) // sets the cell position of the Card
{
	position = pos; // Sets Position
	lastID++;
	cardID = lastID;	////// id gdeed lkol card
}

/////////ely defto gdeed
Card::Card(const Card & other)
	: position(other.position), cardCode(other.cardCode)
{
	lastID++;
	cardID = lastID;	///// el nos5a leha id tany msh nfs id el asly

}

int Card::GetCardID() const
{
	return cardID;
}

void Card::SetCardID(int id)
{
	if (id <= 0)
		return;
	cardID = id;
	if (id > lastID) {
		lastID = id;		///// 3shan el cards el gdeda b3d el open matkrrsh nfs el id
	}

}

void Card::SetPosition(const CellPosition & pos)
{
	position = pos;
}
/////////////////////

CellPosition Card::GetPosition() const
{
	return position;
}

void Card::SetCardCode(string ccode)
{
	cardCode = ccode;
}

string Card::GetCardCode()
{
	return cardCode;
}


void Card::Draw(Output* pOutput, bool highlighted) const
{
	pOutput->DrawCell(position, cardCode, highlighted);
}


void Card::ReadCardInputs(Grid * pGrid)
{
	// we should not make it pure virtual because some Cards doesn't have parameters
	// and if we make it pure virtual, that will make those Cards abstract classes
}

/////////ely defto gdeed
void Card::Save(ofstream &OutFile)
{
	///// el gz2 el moshtrk ben kol el cards: ID Type CellNum
	OutFile << cardID << " " << cardCode << " " << position.GetCellNum();

}

void Card::Load(ifstream &Infile)
{
	///// fadya: el cards ely mlhash inputs mbt2rash 7aga

}
/////////////////////


Card::~Card()
{
}
