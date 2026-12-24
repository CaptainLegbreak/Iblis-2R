struct IAllocator_1409C7D30
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Block_1409C7D30
{
    Block_1409C7D30* pNext;         // 0x00
    unsigned int nUsed;             // 0x08
    unsigned int nPad0C;            // 0x0C
    char aData[0xFF0];              // 0x10
};

struct BlockPool_1409C7D30
{
    IAllocator_1409C7D30* pAllocator;   // 0x00
    Block_1409C7D30* pFree;             // 0x08
};

struct Arena_1409C7D30
{
    BlockPool_1409C7D30* pPool;     // 0x00
    void* p08;                      // 0x08
    Block_1409C7D30* pCurrent;      // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// A 20-byte record in the source's table.
struct Entry_1409E4E60
{
    unsigned int nId;           // 0x00
    unsigned char nKind;        // 0x04
    unsigned char pad05[3];
    int nBase;                  // 0x08
    char gap0C[8];
};

struct Source_1409E4E60
{
    char gap00[0x10];
    unsigned char* pIndex;      // 0x10 record index for each slot
    Entry_1409E4E60* pEntries;  // 0x18
};

// An input item reached through a pointer; the two offsets are in sixteenths.
struct Item_1409E4E60
{
    char gap00[8];
    unsigned long long nValue;  // 0x08
    unsigned int nX;            // 0x10
    unsigned int nY;            // 0x14
};

// A 16-byte copied item, offsets in whole units.
struct OutItem_1409E4E60
{
    unsigned long long nValue;  // 0x00
    unsigned int nX;            // 0x08
    unsigned int nY;            // 0x0C
};

// The 0x20-byte command written to the command buffer.
struct Command_1409E4E60
{
    unsigned int nId;           // 0x00
    unsigned int nSize;         // 0x04
    unsigned char nKind;        // 0x08
    unsigned char pad09[3];
    int nBase;                  // 0x0C
    unsigned int nCount;        // 0x10
    unsigned int pad14;
    OutItem_1409E4E60* pItems;  // 0x18
};

struct Writer_1409E4E60
{
    char gap00[0x40];
    Arena_1409C7D30 tCommands;      // 0x40 command arena
    char gap58[0x10];
    Arena_1409C7D30 tData;          // 0x68 data arena
};

// Writes a command for the source record picked by nSlot (plus nOffset): its id, kind and base (plus nBaseAdd), and a
// copy of nCount items, reached through a pointer array, with their offsets converted from sixteenths.
// 0x00000001409E4E60
void sub_00000001409E4E60(Writer_1409E4E60* pWriter, const Source_1409E4E60* pSource, unsigned int nSlot, unsigned int nOffset,
                          int nBaseAdd, unsigned int nCount, const Item_1409E4E60* const* ppItems)
{
    const Entry_1409E4E60* pEntry = &pSource->pEntries[pSource->pIndex[nSlot] + nOffset];
    const unsigned int nId = pEntry->nId;
    Command_1409E4E60* pCommand = static_cast<Command_1409E4E60*>(pWriter->tCommands.Allocate(0x20, 8));
    pCommand->nId = nId;
    pCommand->nSize = 0x20;
    pCommand->nKind = pEntry->nKind;
    pCommand->nBase = pEntry->nBase + nBaseAdd;
    pCommand->nCount = nCount;
    OutItem_1409E4E60* pOut = static_cast<OutItem_1409E4E60*>(pWriter->tData.Allocate(nCount * 16, 8));
    pCommand->pItems = pOut;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Item_1409E4E60* pItem = ppItems[i];
        pOut[i].nValue = pItem->nValue;
        pOut[i].nX = pItem->nX >> 4;
        pOut[i].nY = pItem->nY >> 4;
    }
}
