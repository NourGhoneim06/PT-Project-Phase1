#include "CardFactory.h"

#include "Card_LDR.h"
#include "Card_SNK.h"
#include "Card_CEL.h"
#include "Card_CRD.h"
#include "Card_MOV.h"
#include "Card_DIC.h"
#include "Card_BNS.h"
#include "Card_KNG.h"
#include "Card_QUN.h"
#include "Card_ROK.h"
#include "Card_NYT.h"

Card* CardFactory::CreateCard(string code, const CellPosition & pos)
{
	///// normal cards
	if (code == "LDR")
		return new Card_LDR(pos);
	if (code == "SNK")
		return new Card_SNK(pos);
	if (code == "CEL")
		return new Card_CEL(pos);
	if (code == "CRD")
		return new Card_CRD(pos);
	if (code == "MOV")
		return new Card_MOV(pos);
	if (code == "DIC")
		return new Card_DIC(pos);
	if (code == "BNS")
		return new Card_BNS(pos);

	///// chess cards
	if (code == "KNG")
		return new Card_KNG(pos);
	if (code == "QUN")
		return new Card_QUN(pos);
	if (code == "ROK")
		return new Card_ROK(pos);
	if (code == "NYT")
		return new Card_NYT(pos);

	return nullptr;

}
