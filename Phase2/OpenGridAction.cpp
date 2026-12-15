#include "OpenGridAction.h"

#include "Grid.h"
#include "Card.h"
#include "CardFactory.h"

#include <fstream>

OpenGridAction::OpenGridAction(ApplicationManager *pApp) : Action(pApp)
{
}

void OpenGridAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage("Enter the file name to open: ");
	fileName = pGrid->GetInput()->GetString(pOut);
	if (fileName != "" && fileName.find('.') == string::npos)
		fileName += ".txt";
	pOut->ClearStatusBar();

}

void OpenGridAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	if (fileName == "")
		return;

	ifstream InFile(fileName);
	if (!InFile.is_open())
	{
		pGrid->PrintErrorMessage("Error: the file does not exist! Click to continue ...");
		return;
	}

	pGrid->ClearAllCards();		///// el grid el 2deem ytms7

	int count = 0;
	InFile >> count;
	for (int i = 0; i < count;i++)
	{
		int id, cellNum;
		string type;
		if (!(InFile >> id >> type >> cellNum))
			break;		///// el file 5ls aw boz

		CellPosition pos(cellNum);
		Card* c1 = CardFactory::CreateCard(type, pos);
		if (c1 == nullptr) {
			string skip;
			getline(InFile, skip);		////// no3 msh m3roof: n3dy el str
			continue;
		}
		c1->SetCardID(id);
		c1->Load(InFile);		///// virtual: kol card t2ra el inputs bta3ha

		if (!c1->HasValidInputs() || pGrid->GetCardAt(pos) != nullptr || !c1->CanBePlacedAt(pGrid, pos) || !pGrid->AddCardToCell(c1)) {
			delete c1;
		}
	}
	InFile.close();

	pGrid->PrintErrorMessage("Grid loaded from " + fileName + ". Click to continue ...");

}

OpenGridAction::~OpenGridAction()
{
}
