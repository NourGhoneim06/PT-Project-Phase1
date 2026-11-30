#ifndef UI_INFO_H
#define UI_INFO_H

#include "CMUgraphicsLib\CMUgraphics.h"

#define NumHorizontalCells 11
#define NumVerticalCells 9
#define MaxPlayerCount 4

enum GUI_MODE		//GUI mode
{
	MODE_DESIGN,	//design mode (startup)
	MODE_PLAY       //play mode
};

enum DESIGN_MODE_ITEMS //the items of the Design Mode (you should add more items)
{
	// Note: Items MUST be ORDERED here as they appear in menu
	// If you want to change the menu items order, change the order here

	ITM_ADD_CARD,
///TODO: Add more items names here
//////////////new thing added by nour

	ITM_SELECT_CARD,
	ITM_COPY_CARD,
	ITM_PASTE_CARD,
	ITM_DELETE_CARD,
	ITM_MOVE_CARD,
	ITM_SHUFFLE_CARD,
	ITM_SAVE_GRID,
	ITM_OPEN_GRID,
///////////

	ITM_EXIT,
	ITM_SWITCH_TO_PLAY_MODE,
	
	DESIGN_ITM_COUNT	// no. of items ==> This should be the last line in this enum
};

enum PLAY_MODE_ITEMS // The items of the Play Mode (you should add more items)
{
	// Note: Items are ORDERED here as they appear in menu
	// If you want to change the menu items order, change the order here

	ITM_ROLL_DICE,
//////////////nour
	ITM_INPUT_DICE_VALUE,
	ITM_NEW_GAME,
ITM_EXIT_PLAY,
///////////nour
	ITM_SWITCH_TO_DESIGN_MODE,

	PLAY_ITM_COUNT		// no. of items ==> This should be the last line in this enum
};


__declspec(selectany) // This line to prevent "redefinition error"

struct UI_Info	//user interface info
{
//////AHMED
	GUI_MODE InterfaceMode;

	int	width, height,		//window width and height
		wx , wy,			//window starting coordinates
		StatusBarHeight,	//status bar height
		ToolBarHeight,		//tool bar height 
		MenuItemWidth;		//width of each item in toolbar menu
	
	int CellHeight;			//height of cell
	int CellWidth;			//width of cell
	
	color MsgColor;			//messages color (in statusbar)
	color PlayerInfoColor;		//players Info color 

	color CellColor_NoCard;	   //cell color if it doesnt have a card
	color CellColor_HasNormCard;   //cell color if it has a normal card
	color CellColor_HasChessCard;  //cell color if it has a chess card

	color ToolBarColor;		//toolbar color (background)
	color StatusBarColor;	//statusbar color (background)

	color GridLineColor;	//color of lines separating adjcnt cells is not highlighted
	color GridHighlightColor;   //color of lines separating adjcnt cells if the cell is highlighted

	int CellNumFont;		//font size of cell numbers
	color CellNumColor;		//cell number color

	int CardCodeFont;		//font size of card codes
	color CardCodeColor;	//card code color

	color PlayerColors[MaxPlayerCount];		//el color bta3 kol player

} UI ;	//create a global object UI
