#pragma once

#include "Grid.h"
#include "Cell.h"

class Player
{
	Cell * pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)
	                       // player number does NOT change after construction (const.)

	int lives;	     	   // current number of player lives
	int health;		       // current value of player's health
	int justRolledDiceNum; // the current dice number which is just rolled by the player

	bool skipNextTurn;	   ///// el DIC card (skip) bt5leeh y3ady el door el gay

public:

	Player(Cell * pCell, int playerNum); // Constructor making any needed initializations

	// ====== Setters and Getters ======

	void SetCell(Cell * cell);		// A setter for the pCell
	Cell* GetCell() const;			// A getter for the pCell

	void SetLives(int lives);		// A setter for the lives
	int GetLives() const;			// a getter for the lives
	///TODO: You can add setters and getters for data members here (if needed)

	/////////ely defto gdeed
	void SetHealth(int health);		///// bt5ly el health mn 0 l 100
	int GetHealth() const;
	int GetPlayerNum() const;
	int GetJustRolledDiceNum() const;	///// el MOV card m7tagaha
	bool IsDead() const;				////// lives = 0
	void SetSkipNextTurn(bool skip);
	bool GetSkipNextTurn() const;
	/////////////////////

	// ====== Drawing Functions ======

	void Draw(Output* pOutput) const;			// Draws the Player's Circle on its current cell

	void ClearDrawing(Output* pOutput) const;	// Clears the Player's Circle from its current cell

	// ====== Game Functions ======

	void Move(Grid * pGrid, int diceNumber);	// Moves the Player with the passed diceNumber 
	                                            // and Applies the card's effect (if any) of the destination cell

	/////////ely defto gdeed
	void Kill(Grid * pGrid);	///// lives-- w health = 100 w yrg3 cell 1

	void MoveTo(Grid * pGrid, const CellPosition & pos, bool applyCard);	///// el cards bt7rk beha el player l cell mo3yna
																			////// (fiha el collision w lw applyCard true t3ml apply lel card ely hnak)
	void Reset(Grid * pGrid);	///// new game: cell 1 w 3 lives w 100 health
	/////////////////////

	void AppendPlayerInfo(string & playersInfo) const; // Appends player's info to the input string, 
	                                                   // for example: P0(health, lives)

};

