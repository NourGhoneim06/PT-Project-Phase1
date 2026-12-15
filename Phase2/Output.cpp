#include "Output.h"

#include "Input.h"

//////////////////////////////////////////////////////////////////////////////////////////

Output::Output()
{
	// Initialize user interface parameters
	UI.InterfaceMode = MODE_DESIGN;

    //widths and heights

	UI.StatusBarHeight = 60;
	UI.ToolBarHeight = 55;
	UI.MenuItemWidth = 55;

	UI.width = 1210; // make it divisible by NumHorizontalCells	
	UI.height = 610;
	UI.wx = 5;
	UI.wy = 5;

	UI.CellWidth = UI.width / NumHorizontalCells;
	UI.CellHeight = (UI.height -  UI.ToolBarHeight - UI.StatusBarHeight) / NumVerticalCells;

	//colors of messages of status bar and players info
	UI.MsgColor = DARKRED;
	UI.PlayerInfoColor = DARKSLATEBLUE;

	// Background Colors of toolbar and statusbar
	UI.ToolBarColor = WHITE;
	UI.StatusBarColor = LIGHTGRAY;

	//line colors of the borders of each cell
	UI.GridLineColor = WHITE;
	UI.GridHighlightColor = DARKRED;

	//cell color if empty w cell number font w color
	UI.CellColor_NoCard = LIGHTSLATEBLUE;
	UI.CellNumFont = 13;
	UI.CellNumColor = UI.GridLineColor;

	//cell color if has normal or chess card w card code font w color
	UI.CellColor_HasNormCard = SALMON;
	UI.CellColor_HasChessCard = MEDIUMSEAGREEN;
	UI.CardCodeFont = 30;
	UI.CardCodeColor = WHITE;

	//colors of the 4 players
	UI.PlayerColors[0] = GOLD;
	UI.PlayerColors[1] = DARKBLUE;
	UI.PlayerColors[2] = WHITE;
	UI.PlayerColors[3] = DARKRED;

	//ncreate el output window
	pWind = CreateWind(UI.width + 15, UI.height, UI.wx, UI.wy);

	// Change the title
	pWind->ChangeTitle("Chess Snakes & Ladders");

	//ncreate el toolbar, grid area w el status bar
	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();

}

//////////////////////////////////////////////////////////////////////////////////////////

window* Output::CreateWind(int w, int h, int x, int y) const
{
	//window object created gowa class output
	window* pW = new window(w, h, x, y);
	return pW;
}

//////////////////////////////////////////////////////////////////////////////////////////

Input* Output::CreateInput() const
{
	//el input object is created gowa class output
	Input* pIn = new Input(pWind);
	return pIn;
}

//======================================================================================//
//								Some Utility Functions										//
//======================================================================================//

int Output::GetCellStartX(const CellPosition & cellPos) const
{
	///TODO: implement the following function as described in Output.h file

	// Hint: use HCell of the passed cellPos and UI.CellWidth

	return cellPos.HCell() * UI.CellWidth;
}

//////////////////////////////////////////////////////////////////////////////////////////

int Output::GetCellStartY(const CellPosition & cellPos) const
{
	///TODO: implement the following function as described in Output.h file

	// Hint: use VCell of the passed cellPos, UI.CellHeight, and UI.ToolBarHeight

	return UI.ToolBarHeight + cellPos.VCell() * UI.CellHeight;
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::DrawCardCode(const CellPosition & cellPos, string cardCode) const
{
	//nget x w y bta3t upper left corner of the cell
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	//ncalculate el cardCode 7yetktb fen
	int x = cellStartX + 0.5 * UI.CellWidth;
	int y = cellStartY + 0.15 * UI.CellHeight;

	//nset pen w el font 2bl el drawing bta3t el string 3ala el window
	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CardCodeFont, BOLD , BY_NAME, "Comic Sans MS");
	///TODO: Draw the string of cardCode in the location (x,y) - one line of code

	pWind->DrawString(x, y, cardCode);

}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::ClearToolBar() const
{
	//clear by drawing a rectangle filled with toolbar background color
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

//======================================================================================//
//								Interface Functions										//
//======================================================================================//

void Output::ClearStatusBar() const
{
	//clear drawing a rectangle filled with statusbar background color
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::ClearGridArea() const
{
	//draw each cell fe el grid
	for (int i = 0; i < NumVerticalCells; i++){
		for (int j = 0; j < NumHorizontalCells; j++) {
			CellPosition cellPos(i, j);
			DrawCell(cellPos); // Initially NO Cards in the cell
		}
	}

}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::CreateDesignModeToolBar() const
{
		/////AHMED
	UI.InterfaceMode = MODE_DESIGN;

	ClearToolBar(); // in order not to draw above the icons of the other mode when you switch	

	// You can draw the tool bar icons in any way you want.
	// Below is one possible way

	// First, prepare List of images for each menu item
	// To control the order of these images in the menu,
	// REORDEER them in UI_Info.h ==> enum DESIGN_MODE_ITEMS
	// ** MAKE SURE THAT THE IMAGES ARE .JPG FILES **
	//awl haga prepare list mn images le kol item fe el menu 3shan ncontrol el order bta3 el images,  n3melohom reorder fe UI_Info.h b3den enum DESIGN_MODE_ITEMS
	//lazem kol el imgaes tkon .jpg
	string MenuItemImages[DESIGN_ITM_COUNT];
	MenuItemImages[ITM_ADD_CARD] = "images\\Menu_Card.jpg";
	MenuItemImages[ITM_EXIT] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "images\\Menu_SwitchToGame.jpg";
	///TODO: Prepare images for each menu item and add it to the list

	MenuItemImages[ITM_SELECT_CARD] = "images\\Menu_SelectCard.jpg";
	MenuItemImages[ITM_COPY_CARD] = "images\\Menu_CopyCard.jpg";
	MenuItemImages[ITM_PASTE_CARD] = "images\\Menu_PasteCard.jpg";
	MenuItemImages[ITM_DELETE_CARD] = "images\\Menu_DeleteCard.jpg";
	MenuItemImages[ITM_MOVE_CARD] = "images\\Menu_MoveCard.jpg";
	MenuItemImages[ITM_SHUFFLE_CARD] = "images\\Menu_ShuffleCard.jpg";
	MenuItemImages[ITM_SAVE_GRID] = "images\\Menu_SaveGrid.jpg";
	MenuItemImages[ITM_OPEN_GRID] = "images\\Menu_OpenGrid.jpg";

	//draw menu item kol wa7da lwa7deeha
	for(int i=0; i < DESIGN_ITM_COUNT; i++){
		pWind->DrawImage(MenuItemImages[i], i*UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
	}
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::CreatePlayModeToolBar() const
{
		/////AHMED
	UI.InterfaceMode = MODE_PLAY;

	ClearToolBar(); // in order not to draw above the icons of the other mode when you switch

	// You can draw the tool bar icons in any way you want.
	// Below is one possible way

	// First, prepare List of images for each menu item
	// To control the order of these images in the menu,
	// REORDER them in UI_Info.h ==> enum PLAY_MODE_ITEMS
	// ** MAKE SURE THAT THE IMAGES ARE .JPG FILES **
	string MenuItemImages[PLAY_ITM_COUNT];
	MenuItemImages[ITM_ROLL_DICE] = "images\\Menu_Dice.jpg";
	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE] = "images\\Menu_SwitchToGrid.jpg";
	///TODO: Prepare images for each menu item and add it to the list

	MenuItemImages[ITM_INPUT_DICE_VALUE] = "images\\Menu_InputDice.jpg";
	MenuItemImages[ITM_NEW_GAME] = "images\\Menu_NewGame.jpg";
	MenuItemImages[ITM_EXIT_PLAY] = "images\\Menu_Exit.jpg";

	// Draw menu item one image at a time
	for(int i=0; i < PLAY_ITM_COUNT; i++){
		pWind->DrawImage(MenuItemImages[i], i*UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
	}
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::PrintMessage(string msg) const	//Prints a message on status bar	
{
	ClearStatusBar();	//lazem n3mel clear 3shan law fe ay previous writing

	//nset pen and font 2bl ma n3mel el drawing bta3t el string on the window
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(18, BOLD , BY_NAME, "Verdana");
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight/1.3), msg);
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::PrintPlayersInfo(string info)
{
	///TODO: Clear what was written on the toolbar

	// Hint: call the output function that clears the play mode toolbar
	CreatePlayModeToolBar();

	// Set the pen and font before drawing the string on the window
	pWind->SetPen(UI.PlayerInfoColor);
	pWind->SetFont(20, BOLD , BY_NAME, "Verdana");

	int w=0, h=0;


	///TODO: Calculate the Width and Height of the string if drawn using the current font 
	// Hint: (Use GetStringSize() window function on variable: info)
	pWind->GetStringSize(w, h, info);

	// Set the start X & Y coordinate of drawing the string
	int x = UI.width - w - 20;    //space 20 2bl 2l right side bta3t el window w "- w" 3shan x is the coordinate of the start point of the string
	int y = (UI.ToolBarHeight - h) / 2; 	//fe el nos of the toolbar height


	///TODO: Draw the string "info" in the specified location (x, y)
	pWind->DrawString(x, y, info);
}

//======================================================================================//
//			         			Game Drawing Functions   								//
//======================================================================================//

void Output::DrawCell(const CellPosition & cellPos, string cardCode, bool highlighted) const
{
	/////AHMED
if(cellPos.IsValidCell() == false){
	//lazem n3mel di 3shan mngherha haykoon fi ivalid cell fi negative position aw show cell num will give out -1
	return;
}
	//ngeeb el cell number w el x w y bta3t el upper left corner
	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	//1-draw the cell itself (el background)

	//2-SetPen() sets el border bta3t el cell based on highlighted wala la2
	if (!highlighted){
		pWind->SetPen(UI.GridLineColor, 1);
	}
	else{
		pWind->SetPen(UI.GridHighlightColor, 1);
	}

	//3-SetBrush() sets el background bta3t el cell based on card existance and type

	if (cardCode == "") {
		//no card
		pWind->SetBrush(UI.CellColor_NoCard);
	}

	///TODO: in the next line, or || the other chess card codes: "QUN", etc.
	else if (cardCode == "KNG" || cardCode == "QUN" || cardCode == "ROK" || cardCode == "NYT"){
		///TODO: set brush with UI.CellColor_HasChessCard
		pWind->SetBrush(UI.CellColor_HasChessCard);
	}

	else {
		//normal card
		///TODO: set brush with UI.CellColor_HasNormCard
		pWind->SetBrush(UI.CellColor_HasNormCard);
	}



	///TODO: Draw the Cell Rectangle using the appropriate coordinates
	// Hint: Calculate the coordinates using: cellStartX, cellStartY, UI.CellWidth, UI.CellHeight
	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);


	//4-draw el cell number (el small number ta7t ymeen)

	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD , BY_NAME, "Verdana");

	int w=0, h=0;
	///TODO: Get the Width and Height of the Cell Number if written using the current font 


	// Hint: (Use GetIntegerSize() window function on variable: cellNum)
	pWind->GetIntegerSize(w, h, cellNum);


	//calculate x w y coordinate lel start point of writing the card number (el point eli fo2 shmal fe el cell num)
	int x = cellStartX + (UI.CellWidth - w - 1);   
	//space 1 from the end of the cell width, "- w" 3shan x is for the start point of cell num (num's left corner)
	int y = cellStartY + (UI.CellHeight - h - 1); 
	//space 1 from the end of the cell height, "- h" 3shan x is for the start point of cell num (num's upper corner)

	///TODO: Draw the Integer cellNum in the x and y location
	pWind->DrawInteger(x, y, cellNum);


	//5-Draw card code

	if (cardCode != ""){ 
		//cardCode == "" means no card
		DrawCardCode(cellPos, cardCode);
	}
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::DrawPlayer(const CellPosition & cellPos, int playerNum, color playerColor) const
{


	///TODO: Validate the playerNum, if not valid, return; out of the function
	// Hint: use the MaxPlayerCount and check the correct range of playerNum
	if (playerNum < 0 || playerNum >= MaxPlayerCount){
		return;
	}
if (cellPos.IsValidCell() == false){
	    return;
	}


	// Get the X & Y coordinates of the start point of the cell (its upper left corner)
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	//calculate el radius of the player Circle
	int radius = UI.CellWidth / 12; // proportional to cell width	

	
	//calculate el horizontal space 2bl ma n3mel el drawing le kol circle lel players
	int ySpace = UI.CellHeight / 8; // proportional to cell height	


	// Note: Players' Circles Locations depending on "playerNum" is as follows:
	// Player_0   player_pos1
	// Player_2   Player_3

	// Calculate the Y coordinate of the center of the player's circle (based on playerNum)
	int y = cellStartY + ySpace + radius + 2;
	if (playerNum == 2 || playerNum == 3)
		y += 2 * radius + 2; //because playerNum 2 w 3 are drawn in the second row of circles

	// Calculate the Y coordinate of the center of the player's circle (based on playerNum)
	int x = cellStartX + radius + 10;
	if (playerNum == 1 || playerNum == 3)
		x += 2 * radius + 4; //because playerNum 1 w 3 are drawn in the second column of circles



	///TODO: Draw the player Circle of "radius" in center point (x,y) 
	// Hint: first set the pen and brush with playerColor before draw the circle (3 lines of code)
	pWind->SetPen(playerColor);
	pWind->SetBrush(playerColor);
	pWind->DrawCircle(x, y, radius);


}

//////////////////////////////////////////////////////////////////////////////////////////

Output::~Output()
{
	// deallocating the window object
	delete pWind;
}

