#include "CMUgraphicsLib\CMUgraphics.h"
#include "CellPosition.h"


class Input;

class Output	
{
private:	
	window* pWind;

public:

int GetCellStartX(const CellPosition & cellPos) const;	//gets x coordinate of the upper left corner of the passed cellposition
	int GetCellStartY(const CellPosition & cellPos) const;	//gets y coordinate of the upper left corner of the passed cellposition
	void DrawCardCode(const CellPosition & cellPos, string cardCode) const;	//draws the passed card code in the passed cellposition
	void ClearToolBar() const; //clears the toolbar by drawing a filled rectangle
	Output(); //constructor
	window* CreateWind(int, int, int , int) const; //creates the application window
	Input* CreateInput() const;	//creates a pointer to the Input object	
	void ClearStatusBar() const; //clears the status bar by drawing a filled rectangle
	void ClearGridArea() const;	 //draws an empty grid (horizontal and vertical lines with empty cells)
	void CreateDesignModeToolBar() const; //creates the design mode toolbar with all its menu icons
	void CreatePlayModeToolBar() const;	 //creates the play mode toolbar with all its menu icons
	void PrintMessage(string msg) const; //prints a message on Status bar
	void PrintPlayersInfo(string info);	 //prints players info on the right side of the toolbar
	void DrawCell(const CellPosition & cellpos, string cardCode="", bool highlighted=false) const;	
	//draws cell rectangle with cell number and card code (if any), cardNum="" means no card if highlighted, the cell border line changes

	void DrawPlayer(const CellPosition & cellPos, int playerNum, color playerColor) const;  
	//draws "player circle" filled with the passed color "playerNum" parameter is used for locating the circle * Players' Circles Locations depending on "playerNum" is as follows: *
	//  Player_0   player_pos1
	//  Player_2   Player_3


	~Output();	//destructor
};
