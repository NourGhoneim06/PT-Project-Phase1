#pragma once

#include "NormalCard.h"

// [ Card_SNK ] Summary:
// Its Apply() Function: moves the player vertically down several rows.
// Its Card Inputs: The number of Rows (> 0) to move down

class Card_SNK : public NormalCard
{
	int rows; ///// 3dd el rows ely ynzlha

public:
	Card_SNK(const CellPosition & pos);

	void SetRows(int rows);

	virtual void ReadCardInputs(Grid * pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual Card* Clone() const;
	virtual void Save(ofstream &OutFile);
	virtual void Load(ifstream &Infile);
	virtual bool CanBePlacedAt(Grid * pGrid, const CellPosition & pos);	///// msh f awel row (el ta7t)

	virtual ~Card_SNK();
};
