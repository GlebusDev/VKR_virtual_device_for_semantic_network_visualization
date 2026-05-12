// Подпрограммы инициализации ФУ
#include "FUini.h"
#include "Consts.h"
#include "ALU.h"
#include "IntAlu.h"
#include "GraphDisplay.h"

using namespace std;


int SizeOfFUType(unsigned int Type) // Объём данных, занимаемый ФУ определенного типа
{
	switch (Type)
	{
	case 8: return sizeof(IntAlu);
	case 18: return sizeof(ALU);
	case 27: return sizeof(GraphDisplay);
	}

	return 0;
}


FU *ConsIni(FU *Bus, FU *TEmpl)
{
	return nullptr;
}

FU *BusIni(FU *BusContext, FU *TEmpl)
{
	return nullptr;
}

FU *LexIni(FU *BusContext, FU *TEmpl)
{
	return nullptr;
}
FU *StrGenIni(FU *BusContext, FU *TEmpl)
{
	return nullptr;
}

FU *FindIni(FU *BusContext, FU *TEmpl)
{
	return nullptr;
}

FU *ListIni(FU *BusContext, FU *TEmpl)
{
	return nullptr;
}

FU* GraphTrasfIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* ALUIni(FU* BusContext, FU* TEmpl)
{
	return (FU*) new ALU(BusContext, TEmpl);
}

FU* InOutIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* AutomatManagerIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* NeuroIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* NetManagerIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
//	return nullptr;
}

FU* SchedulerIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* EventserIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* MeanShiftIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* GaussIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* CellularAutomatIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* CellularAutomatManagerIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* IntAluIni(FU* BusContext, FU* TEmpl)
{
	return (FU*) new IntAlu(BusContext, TEmpl);
}

FU* RouterIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* GatewayIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* StreamFloatALUIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* StreamFloatALUManagerIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* StreamIntALUIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* MatPlotIni(FU* BusContext, FU* TEmpl)
{
	return nullptr;
}

FU* GraphDisplayIni(FU* BusContext, FU* TEmpl)
{
	return (FU*) new GraphDisplay(BusContext, TEmpl);
}
