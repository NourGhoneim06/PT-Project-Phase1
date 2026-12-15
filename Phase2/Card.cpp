#include "Card.h"

int Card::lastID = 0;	///// el static lazem yt3rf mra wa7da fel cpp

Card::Card(const CellPosition & pos) // sets the cell position of the Card
{
	position = pos; // Sets Position
	lastID++;
	cardID = lastID;	////// id gdeed lkol card
	validInputs = true;
}

/////////ely defto gdeed
Card::Card(const Card & other)
	: position(other.position), cardCode(other.cardCode), validInputs(other.validInputs)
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

bool Card::HasValidInputs() const
{
	return validInputs;
}
/////////////////////

CellPosition Card::GetPosition() const
{
	return position;
}

void Card::SetCardCode(string ccode)
{
	///TOODO: Make any needed validations (if any)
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

/////////ely defto gdeed
bool Card::CanBePlacedAt(Grid * pGrid, const CellPosition & pos)
{
	if (!pos.IsValidCell())
		return false;
	int n = pos.GetCellNum();
	if (n == 1 || n == 99)
		return false;		///// mamno3 cards f cell 1 w cell 99
	return true;

}
/////////////////////
