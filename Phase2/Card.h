#pragma once

#include "Player.h"
#include "CellPosition.h"
#include <string>
using namespace std;
#include <fstream>	///// 3shan el save w el load

// Base Class of All Types of Cards
// Note: We will make each type of Card in a separate class because:
// it may have additional data members, in addition, functions like: Apply(), ...etc. have different implementation depending on card type
class Card
{
protected:
	CellPosition position; // The current cell position of the card

	string cardCode; // A string representing the card code

	/////////ely defto gdeed
	int cardID;			  ///// kol card leha id unique
	static int lastID;	  ////// a5er id et3ml (static msh global)

	Card(const Card & other);	///// copy constructor by3ml id gdeed lel nos5a (copy/paste)

	bool validInputs;	 ///// ReadCardInputs t5leeh false lw el user d5l 7aga 8lt
	/////////////////////

public:
	Card(const CellPosition & pos);   // A Constructor for card that takes the cell position of it

	/////////ely defto gdeed
	int GetCardID() const;
	void SetCardID(int id);			   //// mostkhdma fel open
	void SetPosition(const CellPosition & pos);	  ///// mostkhdma fel move w el shuffle w el paste
	bool HasValidInputs() const;
	/////////////////////

	CellPosition GetPosition() const; // The getter of position

	void SetCardCode(string ccode);   // The setter of card number

	string GetCardCode();             // The getter of card number

	void Draw(Output* pOutput, bool highlighted) const;  // Draws a cell containing the "cardCode" in cell "position" with the correct color
	                                                  // It is not a virtual function, because same implementation for any Card Type

	// ============ Virtual Functions ============
	///TODO: For each of the following virtual functions, decide if it should be [ pure ] virtual or not

	virtual void ReadCardInputs(Grid * pGrid);   // It reads the "design-mode" parameters specific for each Card Type
	                                             // It is a virtual function (implementation depends on Card Type)


	virtual void Apply(Grid* pGrid, Player* pPlayer) = 0;  // Applys the effect/action of the card on the passed Player in "play-mode"
	                                                       // For example, applying a ladder card is by moving player up, and so on
														   // It is a virtual function (implementation depends on Card Type)

	// The following functions are examples of what should be supported by the Card class
	// They should be overridden appropriately by each inherited class
	///TODO: Decide the parameters that you should pass to each function ====	

	virtual void Save(ofstream &OutFile);	// Saves the GameObject parameters to the file
	///// msh pure: el card bt save "ID Code CellNum" w kol card t3ml override w tzwd el inputs bta3tha w endl

	virtual void Load(ifstream &Infile);	// Loads and Reads the GameObject parameters from the file
	///// msh pure: el open by2ra ID w Type w CellNum, w Load by2ra el card inputs bs (lw mfee4 msh bt3ml 7aga)

	virtual	color GetCellColor() = 0; // Returns the cell background color of the card type

	/////////ely defto gdeed
	virtual Card* Clone() const = 0;	///// btrg3 nos5a gdeda mn nfs el no3 (copy/paste) mn 8er dynamic_cast

	virtual bool CanBePlacedAt(Grid * pGrid, const CellPosition & pos);	///// el card ynf3 tt7t f el cell de?
																		////// el asly: cell valid w msh 1 w msh 99, w el cards ely leha shroot t3ml override
	/////////////////////

	virtual ~Card(); // A Virtual Destructor
};

