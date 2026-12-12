#include "D2Assert.h"

struct Inner_14027DC30
{
	char pad00[0x10];
	void* pValue;   // +0x10
};

struct Unit_14027DC30
{
	char pad000[0x100];
	Inner_14027DC30* pInner;   // +0x100
};

// 0x000000014027DC30
void* sub_000000014027DC30(Unit_14027DC30* pUnit)
{
	D2_ASSERT(pUnit);
	return pUnit->pInner->pValue;
}
