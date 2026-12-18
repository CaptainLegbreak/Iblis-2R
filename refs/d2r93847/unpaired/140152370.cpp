// Gfx.cpp: stores the record at +0x448 of the unit's gfx data, when it has gfx data.

struct D2UnitStrc;
struct D2GfxListNodeStrc;

struct D2UnitGfxDataStrc
{
    char _unk0x00[0x28];
    void* pBlock;                                    // +0x28
    void* pUnk30;                                    // +0x30
    long long nCapacity;                             // +0x38
    char _unk0x40[0x400];
    D2GfxListNodeStrc* pList;                        // +0x440
    void* pRecord;                                   // +0x448
};

D2UnitGfxDataStrc* sub_000000014009A600(D2UnitStrc* pUnit);   // 0x000000014009A600

// 0x0000000140152370
void sub_0000000140152370(D2UnitStrc* pUnit, void* pRecord)
{
    D2UnitGfxDataStrc* pGfxData = sub_000000014009A600(pUnit);
    if (pGfxData)
    {
        pGfxData->pRecord = pRecord;
    }
}
