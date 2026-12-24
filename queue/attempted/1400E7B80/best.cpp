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

struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
	void Slot0() override;   // 0x00000001405DB460
	void* Allocate(unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140B3AB00
	void Slot2() override;   // 0x0000000140B3AB40
	void Slot3() override;   // 0x0000000140B3ABB0
	void Free(void* pMemory) override;   // 0x0000000140B3ABF0
	virtual void Slot5();   // 0x0000000140B3AC30
};

extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18

// Returns the process allocator, constructing the default one on first use.
// The pointer is volatile so it is stored when the guard runs, as retail does (otherwise our compiler folds it to a constant).
// Actual verified BB4BD0 source inlined by LTCG here; unused out-of-line copy is not a separately submitted neighbor.
__forceinline IAllocator_415AEB00* InlinedAllocator()
{
	static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
	return s_pAllocator;
}

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1400E7B80
{
    int nId;                                // 0x00
    char unk0x04[4];
    const void* pData;                      // 0x08
    char unk0x10[8];
};
extern Entry_1400E7B80 g_00000001418E64C8[175];   // 0x00000001418E64C8
extern int g_0000000141ED4970;   // 0x0000000141ED4970
extern int g_0000000141DE569C;   // 0x0000000141DE569C
extern int g_0000000141DE56A0;   // 0x0000000141DE56A0

struct Grid_1400E7B80
{
    int nRows;                              // 0x00
    char unk0x04[4];
    void* p08;                              // 0x08
    char* pCells;                           // 0x10

    Grid_1400E7B80() : nRows(0), p08(nullptr), pCells(nullptr) {}
};
struct Unit_1400E7B80
{
    int nType;                              // 0x000
    char unk0x004[0x13C];
    Grid_1400E7B80* pGrid;                  // 0x140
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
            if (g_00000001418E64C8[i].pData)
                n = g_00000001418E64C8[i].nId > n ? g_00000001418E64C8[i].nId : n;
        }
        g_0000000141ED4970 = n + 5;
        g_0000000141DE56A0 = Max(g_0000000141ED4970, 0xD3);
        g_0000000141DE569C = Max(g_0000000141ED4970, 0x58);
    }
}

// Adds five rows to the unit's grid, making the grid when there is none.
// 0x00000001400E7B80
Grid_1400E7B80* sub_00000001400E7B80(Unit_1400E7B80* pUnit)
{
    CountColumns();
    D2_ASSERT(pUnit);
    Grid_1400E7B80* pGrid = pUnit->pGrid;
    if (!pGrid)
    {
        pGrid = new (sub_0000000140B3AC60()->Allocate(sizeof(Grid_1400E7B80), 0x10)) Grid_1400E7B80;
        pUnit->pGrid = pGrid;
    }
    int nColumns = g_0000000141ED4970;
    const int nRows = pGrid->nRows + 5;
    switch (pUnit->nType)
    {
    case 0:
        nColumns = g_0000000141DE56A0;
        break;
    case 1:
        nColumns = g_0000000141DE569C;
        break;
    }
    const unsigned long long nBytes = (long long)nRows * nColumns;
    char* const pNew = (char*)InlinedAllocator()->Allocate(nBytes, 0x10);
    memset(pNew, 0, nBytes);
    if (pGrid->pCells)
    {
        memcpy(pNew, pGrid->pCells, (long long)pGrid->nRows * nColumns);
        void* const pOld = pGrid->pCells;
        sub_0000000140B3AC60()->Free(pGrid->pCells);
    }
    pGrid->nRows = nRows;
    pGrid->pCells = pNew;
    return pGrid;
}
