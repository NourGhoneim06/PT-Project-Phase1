#include "Grid.h"

#include "Cell.h"
#include "Card.h"
#include "Player.h"
#include "ChessCard.h"	///// IsInRange w ApplyOnPlayer

Grid::Grid(Input * pInput, Output * pOutput) : pInput(pInput), pOutput(pOutput) // Initializing pInput, pOutput
{
	// Allocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) // to allocate cells from bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // to allocate cells from left to right
		{
			cellList[i][j] = new Cell(i, j);
		}
	}

	// Allocate thePlayer Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		playerList[i] = new Player(cellList[NumVerticalCells-1][0], i); // first cell
		playerList[i]->Draw(pOutput); // initially draw players in the first cell
	}

	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player

	// Initialize clipboard with NULL
	clipboard = NULL;

	// Initialize endGame with false
	endGame = false;

	selectedCard = nullptr;		///// lsa mfee4 select
}


// ========= Adding or Removing Cards to Cells =========


bool Grid::AddCardToCell(Card * pNewCard)  ///TODO: think if any validation is needed
{
	if (pNewCard == nullptr)
		return false;		///// validation: msh hn3ml 7aga b card null

	// Get the cell position of pNewCard
	CellPosition pos = pNewCard->GetPosition();

	if (pos.IsValidCell()) // Check if valid position
	{
		// Get the previous Card of the Cell
		Card * pPrevCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if( pPrevCard)  // the cell already contains a card (if not null)
			return false; // do NOT add and return false

		// Set the card of the Cell with the new card
		cellList[pos.VCell()][pos.HCell()]->SetCard(pNewCard);
		return true; // indicating that addition is done
	}

	return false; // if not a valid position
}

void Grid::RemoveCardFromCell(const CellPosition & pos)
{
	if (pos.IsValidCell()) // Check if valid position
	{
		// Note: you can deallocate the object here before setting the pointer to null if it is needed

		cellList[pos.VCell()][pos.HCell()]->SetCard(NULL);
	}
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
	// Clear the player's circle from the old cell position
	player->ClearDrawing(pOutput);

	// Set the player's CELL with the new position
	Cell * newCell = cellList[newPosition.VCell()][newPosition.HCell()];
	player->SetCell(newCell);	

	// Draw the player's circle on the new cell position
	player->Draw(pOutput);
}


// ========= Setters and Getters Functions =========


Input * Grid::GetInput() const
{
	return pInput;
}

Output * Grid::GetOutput() const
{
	return pOutput;
}

void Grid::SetClipboard(Card * pCard) // to be used in copy/cut
{
	// you may update slightly in implementation if you want (but without breaking responsibilities)
	if (clipboard != nullptr && clipboard != pCard)
		delete clipboard;		///// el copy el gdeed by4eel el 2deem mn el memory
	clipboard = pCard;
}

Card * Grid::GetClipboard() const // to be used in paste
{
	return clipboard;
}

void Grid::SetEndGame(bool endGame)
{
	this->endGame = endGame;
}

bool Grid::GetEndGame() const
{
	return endGame;
}

void Grid::AdvanceCurrentPlayer()
{
	currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount; // this generates value from 0 to MaxPlayerCount - 1 (0 to 3)
}

// ========= Other Getters =========


Player * Grid::GetCurrentPlayer() const
{
	return playerList[currPlayerNumber];
}

/////////ely defto gdeed
Player * Grid::GetPlayerInCell(const CellPosition & pos, Player * except) const
{
	if (!pos.IsValidCell())
		return nullptr;

	Cell * c1 = cellList[pos.VCell()][pos.HCell()];
	for (int i = 0; i < MaxPlayerCount;i++)
	{
		if (playerList[i] != except && !playerList[i]->IsDead() && playerList[i]->GetCell() == c1) {
			return playerList[i];		///// el mayet 5arg el l3ba f msh bn3ddo
		}
	}

	return nullptr;

}

void Grid::SetSelectedCard(Card * pCard)
{
	selectedCard = pCard;
}

Card * Grid::GetSelectedCard() const
{
	return selectedCard;
}

void Grid::SetCurrentPlayer(int playerNum)
{
	if (playerNum >= 0 && playerNum < MaxPlayerCount)
		currPlayerNumber = playerNum;
}

Card * Grid::GetCardAt(const CellPosition & pos) const
{
	if (!pos.IsValidCell())
		return nullptr;
	return cellList[pos.VCell()][pos.HCell()]->GetCard();
}

void Grid::SetCellHighlight(const CellPosition & pos, bool highlighted)
{
	if (pos.IsValidCell())
		cellList[pos.VCell()][pos.HCell()]->SetHighlighted(highlighted);
}

int Grid::CountCards() const
{
	int count = 0;
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells;j++)
		{
			if (cellList[i][j]->GetCard() != nullptr)
				count++;
		}
	}
	return count;
}

int Grid::CountCardsOfCode(string code) const
{
	int count = 0;
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells;j++)
		{
			Card* c1 = cellList[i][j]->GetCard();
			if (c1 != nullptr && c1->GetCardCode() == code) {
				count++;
			}
		}
	}
	return count;

}

void Grid::SaveAll(ofstream & OutFile) const
{
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells;j++)
		{
			Card* c1 = cellList[i][j]->GetCard();
			if (c1 != nullptr)
				c1->Save(OutFile);		///// virtual: kol card bt-save nfsaha (mfee4 dynamic_cast)
		}
	}

}

void Grid::ClearAllCards()
{
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells;j++)
		{
			delete cellList[i][j]->GetCard();
			cellList[i][j]->SetCard(nullptr);
			cellList[i][j]->SetHighlighted(false);
		}
	}
	selectedCard = nullptr;

}

Card * Grid::GetNextCard(const CellPosition & pos) const
{
	for (int n = pos.GetCellNum() + 1; n <= NumVerticalCells * NumHorizontalCells;n++)
	{
		CellPosition c1(n);
		Card* card = cellList[c1.VCell()][c1.HCell()]->GetCard();
		if (card != nullptr)
			return card;
	}
	return nullptr;
}

Card * Grid::GetPrevCard(const CellPosition & pos) const
{
	for (int n = pos.GetCellNum() - 1; n >= 1;n--)
	{
		CellPosition c1(n);
		Card* card = cellList[c1.VCell()][c1.HCell()]->GetCard();
		if (card != nullptr)
			return card;
	}
	return nullptr;

}

void Grid::HighlightRange(ChessCard * pChess, bool highlighted)
{
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells;j++)
		{
			if (pChess->IsInRange(cellList[i][j]->GetCellPosition()))
				cellList[i][j]->SetHighlighted(highlighted);
		}
	}
	DrawCellsAndPlayers();		///// f el play mode el UpdateInterface msh btrsm el cells
}

void Grid::ApplyToPlayersInRange(ChessCard * pChess)
{
	for (int i = 0; i < MaxPlayerCount;i++)
	{
		if (!playerList[i]->IsDead() && pChess->IsInRange(playerList[i]->GetCell()->GetCellPosition())) {
			pChess->ApplyOnPlayer(this, playerList[i]);
		}
	}

}

bool Grid::AnyPlayerInRange(ChessCard * pChess) const
{
	for (int i = 0; i < MaxPlayerCount;i++)
	{
		if (!playerList[i]->IsDead() && pChess->IsInRange(playerList[i]->GetCell()->GetCellPosition()))
			return true;
	}
	return false;
}

void Grid::ResetAllPlayers()
{
	for (int i = 0; i < MaxPlayerCount;i++)
	{
		playerList[i]->Reset(this);
	}
}

void Grid::ClearAllHighlights()
{
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells;j++)
			cellList[i][j]->SetHighlighted(false);
	}

}

void Grid::DrawCellsAndPlayers() const
{
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells;j++)
		{
			cellList[i][j]->Draw(pOutput);
		}
	}
	for (int i = 0; i < MaxPlayerCount;i++)
	{
		playerList[i]->Draw(pOutput);
	}
}
/////////////////////

// ========= User Interface Functions =========


void Grid::UpdateInterface() const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// 1- Draw cells with or without cards 
		for (int i = NumVerticalCells-1; i >= 0 ; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				cellList[i][j]->Draw(pOutput);
			}
		}

		// 2- Draw players
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->Draw(pOutput);
		}
	}
	else // In PLAY Mode
	{
		// 1- Print Player's Info
		string playersInfo = "";
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->AppendPlayerInfo(playersInfo); // passed by reference
			if (i < MaxPlayerCount-1) // except the last player
				playersInfo += ", ";
		}
		playersInfo += " | Curr = " + to_string(currPlayerNumber);

		pOutput->PrintPlayersInfo(playersInfo);

		// Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
		//       so we do NOT need draw all players again in UpdateInterface() of the Play mode
		// In addition, cards do NOT change positions in Play Mode, so need to draw them here too
	}
}

void Grid::PrintErrorMessage(string msg)
{
	pOutput->PrintMessage(msg);
	int x, y;
	pInput->GetPointClicked(x, y);
	pOutput->ClearStatusBar();
}


Grid::~Grid()
{
	delete pInput;
	delete pOutput;

	delete clipboard;	///// el exit lazem yms7 kol el memory

	// Deallocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			delete cellList[i][j]->GetCard();	///// el card ely f el cell
			delete cellList[i][j];
		}
	}

	// Deallocate the Player Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		delete playerList[i];
	}
}
