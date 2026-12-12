#include "Player.h"

#include "NormalCard.h"
#include "ChessCard.h"

Player::Player(Cell * pCell, int playerNum) : lives(3), health(100), playerNum(playerNum)
{
	this->pCell = pCell;

	// Make all the needed initialization or validations
	justRolledDiceNum = 0;	///// lsa m3mlsh roll
}

// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetLives(int lives)
{
	// Make any needed validations
	if (lives < 0)
		lives = 0;
	if (lives > 3)
		lives = 3;		////// el lives mn 0 l 3 bs
	this->lives = lives;
}

int Player::GetLives() const
{
	return lives;
}

/////////ely defto gdeed
void Player::SetHealth(int health)
{
	if (health < 0)
		health = 0;
	if (health > 100)
		health = 100;
	this->health = health;

}

int Player::GetHealth() const
{
	return health;
}

int Player::GetPlayerNum() const
{
	return playerNum;
}

int Player::GetJustRolledDiceNum() const
{
	return justRolledDiceNum;
}

bool Player::IsDead() const
{
	return lives == 0;
}
/////////////////////

// ====== Drawing Functions ======

void Player::Draw(Output* pOutput) const
{
	color playerColor = UI.PlayerColors[playerNum];

	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);

}

void Player::ClearDrawing(Output* pOutput) const
{
	// To remove the player from cell, draw the player circle with the cell background color

	color cellColor;

	Card* c1 = pCell->GetCard();
	if (c1 != nullptr)
		cellColor = c1->GetCellColor();		///// virtual: normal aw chess mn 8er dynamic_cast
	else
		cellColor = UI.CellColor_NoCard;

	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);

}

// ====== Game Functions ======

void Player::Move(Grid * pGrid, int diceNumber)
{
	/////////ely defto gdeed
	if (IsDead())
		return;		///// el mayet mbyl3bsh

	// 1- Set the justRolledDiceNum with the passed diceNumber, this data is used in some cards
	justRolledDiceNum = diceNumber;

	// 2- Get the player current cell position, say "position", and add to it the diceNumber to update it with the new position
	CellPosition position = pCell->GetCellPosition();
	int newNum = position.GetCellNum() + diceNumber;

	if (newNum > 100) {
		pGrid->PrintErrorMessage("P" + to_string(playerNum) + ": the roll exceeds 100, you will not move. Click to continue ...");
		return;		////// el roll ely ytl3 bra 100 byt4al
	}

	if (newNum == 100)
	{
		///// 100 = 5atwa b3d a5er cell (99) => keda ksb
		pGrid->UpdatePlayerCell(this, CellPosition(99));
		pGrid->SetEndGame(true);
		pGrid->PrintErrorMessage("P" + to_string(playerNum) + " is the winner! Click to continue ...");
		return;
	}

	position.AddCellNum(diceNumber);

	// 4- If the destination cell of the move contains another existing player, kill the existing player (Collision Rule)
	Player* p1 = pGrid->GetPlayerInCell(position, this);
	if (p1 != nullptr && position.GetCellNum() != 1)	///// cell 1 bs ely tsh5l aktr mn player
		p1->Kill(pGrid);

	// 3- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed "position" (the updated one)
	pGrid->UpdatePlayerCell(this, position);

	// 5- Apply() the card of the reached destination cell (if any)
	Card* c1 = pCell->GetCard();
	if (c1 != nullptr)
		c1->Apply(pGrid, this);		///// virtual: kol card t3ml el apply bta3ha
	/////////////////////

}

/////////ely defto gdeed
void Player::Kill(Grid * pGrid)
{
	if (IsDead())
		return;

	lives--;
	health = 100;
	pGrid->UpdatePlayerCell(this, CellPosition(1));		///// yrg3 cell 1 (w lw lives b2t 0 yfdl feha)

}
/////////////////////

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(health) + ", ";
	playersInfo += to_string(lives) + ")";
}
