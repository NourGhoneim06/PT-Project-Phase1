#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <time.h> // used to in srand to generate random numbers with different seed

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// no parameters to read from user
}

void RollDiceAction::Execute()
{
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	Grid* pGrid = pManager->GetGrid();

	// 1- Check if the Game is ended (Use the GetEndGame() function of pGrid), if yes, make the appropriate action
	if (pGrid->GetEndGame())
	{
		pGrid->PrintErrorMessage("The game is over! Press New Game to play again. Click to continue ...");
		return;
	}

	// -- If not ended, do the following --:

	// 3- Get the "current" player from pGrid
	Player* p1 = pGrid->GetCurrentPlayer();

	/////////ely defto gdeed
	if (p1->IsDead()) {
		pGrid->PrintErrorMessage("P" + to_string(p1->GetPlayerNum()) + " is dead and can not play. Click to continue ...");
		pGrid->AdvanceCurrentPlayer();
		return;		///// el mayet by3dy doro
	}

	if (p1->GetSkipNextTurn())
	{
		p1->SetSkipNextTurn(false);
		pGrid->PrintErrorMessage("P" + to_string(p1->GetPlayerNum()) + " skips this turn (Dice Roll card). Click to continue ...");
		pGrid->AdvanceCurrentPlayer();
		return;
	}
	/////////////////////

	// 2- Generate a random number from 1 to 6 --> This step is done for you
	srand((int)time(NULL)); // time is for different seed each run
	int diceNumber = 1 + rand() % 6; // from 1 to 6 --> should change seed

	pGrid->GetOutput()->PrintMessage("Dice Value = " + to_string(diceNumber));

	// 4- Move the currentPlayer using function Move of class player
	p1->Move(pGrid, diceNumber);

	// 5- Advance the current player number of pGrid
	if (!pGrid->GetEndGame())
		pGrid->AdvanceCurrentPlayer();		////// lw 7d ksb el curr yfdl 3leh

}

RollDiceAction::~RollDiceAction()
{
}
