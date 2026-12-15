#include "SaveGridAction.h"

#include "Grid.h"

#include <fstream>

SaveGridAction::SaveGridAction(ApplicationManager *pApp) : Action(pApp)
{
}

void SaveGridAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage("Enter the file name to save the grid in: ");
	fileName = pGrid->GetInput()->GetString(pOut);
	if (fileName != "" && fileName.find('.') == string::npos)
		fileName += ".txt";		///// lw mktbsh extension
	pOut->ClearStatusBar();
}

void SaveGridAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	if (fileName == "")
		return;		///// das escape

	ofstream OutFile(fileName);
	if (!OutFile.is_open()) {
		pGrid->PrintErrorMessage("Error: can not open the file! Click to continue ...");
		return;
	}

	OutFile << pGrid->CountCards() << endl;		///// awel str 3dd el cards
	pGrid->SaveAll(OutFile);
	OutFile.close();

	pGrid->PrintErrorMessage("Grid saved in " + fileName + ". Click to continue ...");

}

SaveGridAction::~SaveGridAction()
{
}
