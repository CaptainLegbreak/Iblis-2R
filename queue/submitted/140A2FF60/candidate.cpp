#include <intrin.h>

struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;                            // 0x08
};
void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

struct View_140A2FF60
{
    void* pVtable;
    char unk0x08[0x8];
    void* pHandle;                          // 0x10
    char unk0x18[0x20];
    Resource_140A2F2A0* pRef;               // 0x38
};
struct Range_140A2F2F0
{
    int nKind;                              // 0x00
    int unk0x04;
    int nOffset;                            // 0x08
    int unk0x0C;
};
struct Table_140A2F2F0
{
    Range_140A2F2F0* pRanges;               // 0x00
    void* unk0x08;
    int nBase;                              // 0x10
};
struct Object_140A2FF60
{
    char unk0x000[0x38];
    void* pTracker;                         // 0x038
    char unk0x040[0xF8];
    unsigned long long nDirtyTables;        // 0x138
    char unk0x140[0x20];
    Table_140A2F2F0* pTables;               // 0x160
    char unk0x168[0x8];
    void** ppHandles;                       // 0x170

    void sub_0000000140A2FF60(unsigned int nTable, unsigned int nRange, unsigned int nFirst, unsigned int nCount, View_140A2FF60* const* ppViews);
};

// Copies the views' handles into the table's range, marks the table dirty and tracks the views' resources.
// 0x0000000140A2FF60
void Object_140A2FF60::sub_0000000140A2FF60(unsigned int nTable, unsigned int nRange, unsigned int nFirst, unsigned int nCount, View_140A2FF60* const* ppViews)
{
    const Table_140A2F2F0& tTable = pTables[nTable];
    void** ppTo = &ppHandles[tTable.pRanges[nRange].nOffset + tTable.nBase + nFirst];
    for (unsigned int i = 0; i < nCount; ++i)
        ppTo[i] = ppViews[i]->pHandle;
    nDirtyTables |= 1ull << nTable;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Resource_140A2F2A0* pRef = ppViews[i]->pRef;
        if (pRef && pRef->pData)
            sub_0000000140A1EA30(pTracker, pRef);
    }
}
