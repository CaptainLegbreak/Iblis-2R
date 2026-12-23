#include "D2Assert.h"
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};

struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
	void Slot0() override;   // 0x000000014064AC10
	void* Allocate(unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140BB4A70
	void Slot2() override;   // 0x0000000140BB4AB0
	void Slot3() override;   // 0x0000000140BB4B20
	void Free(void* pMemory) override;   // 0x0000000140BB4B60
	virtual void Slot5();   // 0x0000000140BB4BA0
};

extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

// Returns the process allocator, constructing the default one on first use.
// The pointer is volatile so it is stored when the guard runs, as retail does (otherwise our compiler folds it to a constant).
// Actual verified BB4BD0 source inlined by LTCG here; unused out-of-line copy is not a separately submitted neighbor.
__forceinline IAllocator_415AEB00* InlinedAllocator()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
	return s_pAllocator;
}

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_140103FA0
{
    int nId;                                // 0x00
    char unk0x04[4];
    const void* pData;                      // 0x08
    char unk0x10[8];
};
extern Entry_140103FA0 g_00000001419D54A8[175];   // 0x00000001419D54A8
extern int g_0000000141ED4970;   // 0x0000000141ED4970
extern int g_0000000141ED4974;   // 0x0000000141ED4974
extern int g_0000000141ED4978;   // 0x0000000141ED4978

struct Grid_140103FA0
{
    int nRows;                              // 0x00
    char unk0x04[4];
    void* p08;                              // 0x08
    char* pCells;                           // 0x10

    Grid_140103FA0() : nRows(0), p08(nullptr), pCells(nullptr) {}
};
struct Unit_140103FA0
{
    int nType;                              // 0x000
    char unk0x004[0x13C];
    Grid_140103FA0* pGrid;                  // 0x140
};

static __forceinline int Max(int a, int b) { return a > b ? a : b; }

// Counts the columns of the grids once, from the highest id of the entries in use.
static __forceinline void CountColumns()
{
    if (g_0000000141ED4970 == 0)
    {
        int n = 0;
        for (int i = 0; i < 175; ++i)
        {
            for (int nOnce = 1; nOnce; --nOnce) {}
            if (g_00000001419D54A8[i].pData)
                n = g_00000001419D54A8[i].nId > n ? g_00000001419D54A8[i].nId : n;
        }
        g_0000000141ED4970 = n + 5;
        g_0000000141ED4978 = Max(g_0000000141ED4970, 0xD3);
        g_0000000141ED4974 = Max(g_0000000141ED4970, 0x58);
    }
}

// Adds five rows to the unit's grid, making the grid when there is none.
// 0x0000000140103FA0
Grid_140103FA0* sub_0000000140103FA0(Unit_140103FA0* pUnit)
{
    CountColumns();
    D2_ASSERT(pUnit);
    Grid_140103FA0* pGrid = pUnit->pGrid;
    if (!pGrid)
    {
        pGrid = new (sub_0000000140BB4BD0()->Allocate(sizeof(Grid_140103FA0), 0x10)) Grid_140103FA0;
        pUnit->pGrid = pGrid;
    }
    int nColumns = g_0000000141ED4970;
    const int nRows = pGrid->nRows + 5;
    switch (pUnit->nType)
    {
    case 0:
        nColumns = g_0000000141ED4978;
        break;
    case 1:
        nColumns = g_0000000141ED4974;
        break;
    }
    const unsigned long long nBytes = (long long)nRows * nColumns;
    char* const pNew = (char*)InlinedAllocator()->Allocate(nBytes, 0x10);
    memset(pNew, 0, nBytes);
    if (pGrid->pCells)
    {
        memcpy(pNew, pGrid->pCells, (long long)pGrid->nRows * nColumns);
        void* const pOld = pGrid->pCells;
        sub_0000000140BB4BD0()->Free(pGrid->pCells);
    }
    pGrid->nRows = nRows;
    pGrid->pCells = pNew;
    return pGrid;
}
