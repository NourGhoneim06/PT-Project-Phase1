#include "Input.h"

#include "Output.h"

//======================================================================================//
//								General Functions									    //
//======================================================================================//

Input::Input(window* pW) 
{
	pWind = pW; // point to the passed window
}

////////////////////////////////////////////////////////////////////////////////////////// 

void Input::GetPointClicked(int &x, int &y) const
{
	pWind->WaitMouseClick(x, y); // Note: x and y of WaitMouseClick are sent by reference
}

////////////////////////////////////////////////////////////////////////////////////////// 

string Input::GetString(Output *pO) const 
{
	string Label;
	char Key;
	while(1)
	{
		pWind->WaitKeyPress(Key);
		if(Key == 27 )	// ESCAPE key is pressed
			return "";	// returns nothing as user has cancelled label
		if(Key == 13 )	// ENTER key is pressed
			return Label;
		if((Key == 8) && (Label.size() >= 1))	// BackSpace is pressed
			Label.resize(Label.size() -1 );			
		else
			Label += Key;
		if (pO)
			pO->PrintMessage(Label);
	}
}

////////////////////////////////////////////////////////////////////////////////////////// 

int Input::GetInteger(Output *pO) const 
{
	///TODO: implement the GetInteger function as described in Input.h file 


	// Note: stoi(s) converts string s into its equivalent integer (for example, "55" is converted to 55)

	string s = GetString(pO);

	// stoi throws if the string is empty or not a number, so return -1 in that case
	try
	{
		return stoi(s);
	}
	catch (...)
	{
		return -1;
	}

}

//======================================================================================//
//								Game  Functions									        //
//======================================================================================//

ActionType Input::GetUserAction() const
{	
	int x = -1, y = -1;
	GetPointClicked(x, y); 

	//  ============ GUI in the Design mode ============
	if ( UI.InterfaceMode == MODE_DESIGN )	
	{
		// [1] If user clicks on the Toolbar
		if ( y >= 0 && y < UI.ToolBarHeight)
		{	
			// Check which Menu item was clicked
			// ==> This assumes that menu items are lined up horizontally <==

			int ClickedItemOrder = (x / UI.MenuItemWidth);

			// Divide x coord of the point clicked by the menu item width (integer division)
			// If division result is 0 ==> first item is clicked, if 1 ==> 2nd item and so on

			switch (ClickedItemOrder)
			{
			case ITM_ADD_CARD: return ADD_CARD;
			case ITM_EXIT: return EXIT;
			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;
			///TODO: Add cases for the other items of Design Mode

				/////////ely defto gdeed
			
			case ITM_SELECT_CARD: return SELECT_CARD;
			case ITM_COPY_CARD: return COPY_CARD;
			case ITM_PASTE_CARD: return PASTE_CARD;
			case ITM_DELETE_CARD: return DELETE_CARD;
			case ITM_MOVE_CARD: return MOVE_CARD;
			case ITM_SHUFFLE_CARD: return SHUFFLE_CARD;
			case ITM_SAVE_GRID: return SAVE_GRID;
			case ITM_OPEN_GRID: return OPEN_GRID;
				/////////////////////
			default: return EMPTY;	// A click on empty place in toolbar
			}
		}

		// [2] User clicks on the grid area
		if ( (y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;	
		}

		// [3] User clicks on the status bar
		return STATUS;
	}

	// ============ GUI in the Play mode ============
	else	
	{
		///TODO:
		// perform checks similar to Design mode checks above for the Play Mode
		// and return the corresponding ActionType

		//////////[removed] return TO_DESIGN_MODE;	// just for now ==> This should be updated
		// If user clicks on the Toolbar
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			int ClickedItemOrder = (x / UI.MenuItemWidth);

			switch (ClickedItemOrder){
			case ITM_ROLL_DICE: return ROLL_DICE;
			case ITM_INPUT_DICE_VALUE: return INPUT_DICE_VALUE;
			case ITM_NEW_GAME: return NEW_GAME;
			case ITM_EXIT_PLAY: return EXIT;
			case ITM_SWITCH_TO_DESIGN_MODE: return TO_DESIGN_MODE;
			default: return EMPTY;	
			}
		}

		// User clicks on the grid area
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}
		else return STATUS; // User clicks on the status bar
	}

}

////////////////////////////////////////////////////////////////////////////////////////// 

CellPosition Input::GetCellClicked() const
{
	int x,y;
	pWind->WaitMouseClick(x, y);	// Get the coordinates of the user click

	CellPosition cellPos;
			///TODO: SetHCell and SetVCell of the object cellPost appropriately

	
	if ( y >= UI.ToolBarHeight && y < (UI.height - UI.StatusBarHeight))
	{

		// if x is outside.... SetHCell is out of scope and the cell stays -1,-1
		////////added
		if (cellPos.SetHCell(x / UI.CellWidth))
		{
			if (!cellPos.SetVCell((y - UI.ToolBarHeight) / UI.CellHeight))
				cellPos = CellPosition();
		}
		///////////
	}

	return cellPos;
}

////////////////////////////////////////////////////////////////////////////////////////// 

/////////ely defto gdeed
bool Input::GetCellClickedOrQuit(CellPosition & cell) const
{
	int x, y;
	char key;
	pWind->FlushMouseQueue();
	pWind->FlushKeyQueue();		///// nms7 ay click aw zorar 2deem

	while (true)
	{
		if (pWind->GetKeyPress(key) != NO_KEYPRESS) {
			if (key == 'q' || key == 'Q')
				return false;
		}

		if (pWind->GetMouseClick(x, y) != NO_CLICK)
		{
			cell = CellPosition();
			if (y >= UI.ToolBarHeight && y < (UI.height - UI.StatusBarHeight))
			{
				if (cell.SetHCell(x / UI.CellWidth))
				{
					if (!cell.SetVCell((y - UI.ToolBarHeight) / UI.CellHeight))
						cell = CellPosition();
				}
			}
			return true;
		}
		Sleep(10);	////// 3shan mn2klsh el cpu

	}

}
/////////////////////
