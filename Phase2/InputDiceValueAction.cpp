#include "InputDiceValueAction.h"

#include "Grid.h"
#include "Player.h"

InputDiceValueAction::InputDiceValueAction(ApplicationManager *pApp) : Action(pApp)
{
	diceNumber = -1;
}

void InputDiceValueAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage("Enter the dice value (from 1 to 6): ");
	diceNumber = pIn->GetInteger(pOut);
	pOut->ClearStatusBar();

}

void InputDiceValueAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	if (pGrid->GetEndGame())
	{
		pGrid->PrintErrorMessage("The game is over! Press New Game to play again. Click to continue ...");
		return;
	}

	Player* p1 = pGrid->GetCurrentPlayer();

	if (p1->IsDead()) {
		pGrid->PrintErrorMessage("P" + to_string(p1->GetPlayerNum()) + " is dead and can not play. Click to continue ...");
		pGrid->AdvanceCurrentPlayer();
		return;
	}

	if (p1->GetSkipNextTurn())
	{
		p1->SetSkipNextTurn(false);
		pGrid->PrintErrorMessage("P" + to_string(p1->GetPlayerNum()) + " skips this turn (Dice Roll card). Click to continue ...");
		pGrid->AdvanceCurrentPlayer();
		return;
	}

	ReadActionParameters();

	if (diceNumber < 1 || diceNumber > 6) {
		pGrid->PrintErrorMessage("Error: the dice value must be from 1 to 6! Click to continue ...");
		return;		///// mfee4 7araka w el door msh by3dy
	}

	pGrid->GetOutput()->PrintMessage("Dice Value = " + to_string(diceNumber));

	p1->Move(pGrid, diceNumber);

	if (!pGrid->GetEndGame())
		pGrid->AdvanceCurrentPlayer();

}

InputDiceValueAction::~InputDiceValueAction()
{
}
