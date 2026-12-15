#pragma once

#include "UI_Info.h"
#include "DEFS.h"

#include "Input.h"
#include "Output.h"
#include "CellPosition.h"
#include <fstream>		///// SaveAll

// forward declarations (the includes are in the cpp)
class Cell;
class Card;
class Player;
class ChessCard;	///// el chess range

class Grid
{
	Output * pOutput;   // A pointer to the Output object
	Input * pInput;     // A pointer to the Input object

	Cell * cellList[NumVerticalCells][NumHorizontalCells];  // An array of "Pointers" to All Cells of the Grid Cells
															// We make it array of pointers not objects because
															// there are NO default constructor for class Cell

	Player* playerList[MaxPlayerCount]; // An array of "Pointers" to the Players of the Game (MaxPlayerCount Players)
	int currPlayerNumber;   // The player number that has the turn to play 
							// currPlayerNumber is: from 0 to MaxPlayerCount - 1

	Card * clipboard;	   // This is used in general in copy/cut/paste card (should be set in copy/cut and got in paste)

	bool endGame;	       // A boolean indicating if the Game is ended or not (a player reaches the end cell of the grid or not)

	Card * selectedCard;   ///// el card ely et3mlha select (copy/delete/move/shuffle bysht8lo 3leha)

public:

	Grid(Input * pInput, Output * pOutput);	  // Gives the Grid a Pointer to the Output Object and the Input Object
										      // and makes any needed initializations

	// ========= Adding or Removing Cards to Cells =========

	bool AddCardToCell(Card * pNewCard);		 // Adds a Card to the Cell of its "position" data member
	                                             // only if the Cell does NOT already contain an object, 
	                                             // otherwise return false and don't add

	void RemoveCardFromCell(const CellPosition & pos); // Removes the Card of the Cell of the passed "position"

	void UpdatePlayerCell(Player * player, const CellPosition & newPosition); // Update the player's pCell with the cellList's Cell pointer of the "newPosition",
	                                                                          // Clears the player's circle from the previous cell
	    																	  // and  Draws it in the new cell

	// ========= Setters and Getters Functions =========

	Input * GetInput() const;	// Gets a Pointer to the Input
	Output * GetOutput() const; // Gets a Pointer to the Output 

	void SetClipboard(Card * card);  // A setter to be used in copy/cut (in order NOT to break class responsibilities)
	Card * GetClipboard() const;	 // A getter to be used in paste (in order NOT to break class responsibilities)

	void SetEndGame(bool endGame);	 // A setter for endGame data member
	bool GetEndGame() const;		 // A getter for endGame data member

	void AdvanceCurrentPlayer();     // Increments the currPlayerNum and if reaches MaxPlayerCount reset to 0 (using %)
	///TODO: add any needed setter/getter "EXCEPT" ANY setters or getters of "cellList" or "playerList" (Forbidden for class Responsibilities)

	/////////ely defto gdeed
	Player * GetPlayerInCell(const CellPosition & pos, Player * except) const;	///// btlf 3la el players w trg3 ely f el cell de (8er "except")
																				////// lw mfee4 trg3 nullptr (mostkhdma fel collision)

	void SetSelectedCard(Card * pCard);
	Card * GetSelectedCard() const;

	void SetCurrentPlayer(int playerNum);	///// new game btrg3o 0

	Card * GetCardAt(const CellPosition & pos) const;	///// el card ely f cell (msh el cellList kolha)
	void SetCellHighlight(const CellPosition & pos, bool highlighted);

	// ========= Functions that only loop on cellList / playerList and call functions =========

	int CountCards() const;							 ///// 3dd el cards (awel str fel file)
	int CountCardsOfCode(string code) const;		 ///// el KNG m7tagaha (max 2)
	void SaveAll(ofstream & OutFile) const;			 ///// btndh Save() bta3t kol card
	void ClearAllCards();							 ///// el open: tms7 kol el cards

	Card * GetNextCard(const CellPosition & pos) const;	 ///// awel card b3d el cell de (CRD)
	Card * GetPrevCard(const CellPosition & pos) const;	 ///// awel card 2bl el cell de (CRD)

	void HighlightRange(ChessCard * pChess, bool highlighted);	///// t3ml highlight l kol cells el range
	void ApplyToPlayersInRange(ChessCard * pChess);			///// btndh ApplyOnPlayer lkol player f el range
	bool AnyPlayerInRange(ChessCard * pChess) const;

	void ResetAllPlayers();		///// btndh Reset() lkol player
	void ClearAllHighlights();
	void DrawCellsAndPlayers() const;	///// trsm kol el cells w b3dha el players
	/////////////////////

	// ========= Other Getters =========
	
	Player * GetCurrentPlayer() const;	// Gets a Pointer to the Current Player	                                    

	// ========= User Interface Functions =========

	void UpdateInterface() const;		// It Updates the Grid according to the last state of the game
	                                    // In Design mode, it draws all cells/cards THEN all players
	                                    // In Play mode, it only draws the player's info on the right side of the toolbar
	                                    // Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
	                                    //       and the cards positions do NOT change already in Play Mode

	void PrintErrorMessage(string msg); // Prints an error message on statusbar, Waits for mouse click then clears statusbar
									    // We added this function once here because it is used many times by other classes

	~Grid(); // A destructor for any needed deallcations
};

