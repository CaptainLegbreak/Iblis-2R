// PALSHIFT_AllocPalShiftEntries (PalShift.cpp). Shape from Iblis-Codex's 1.14d body (0x00476EA0, credit Codex). In
// D2R the data tables are chosen per data version (inlined across files by LTCG), memory comes from the allocator
// interface and the files are read through the file interface.
// iblis: std:c++17
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned __int64 size_t;

struct D2PalShiftEntryStrc
{
    int nUnk0x00;                           // 0x00
    int nId;                                // 0x04
    char unk0x08[0x10 - 0x08];
};

struct D2DataTablesStrc
{
    char unk0x00[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(size_t nSize, size_t nAlignment);
};

struct D2ArchiveFileStrc;

struct D2ArchiveStrc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void CloseFile(D2ArchiveFileStrc* pFile);
};

struct D2ArchiveFileStrc
{
    virtual void Slot0();
    virtual void Read(void* pBuffer, size_t* pSize);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual D2ArchiveStrc* GetArchive();

    char unk0x08[0x130 - 0x08];
    bool bUnk0x130;                         // 0x130
};

extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
D2ArchiveFileStrc* sub_00000001407C3200(const char* szFile);   // 0x00000001407C3200
// iblis: differs opens the file by its path and is used here through the type it returns; the other unit uses raw pointers
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
extern D2PalShiftEntryStrc* gpPalShiftEntries;   // 0x0000000141ED2288
extern void* gpPalShiftList;   // 0x0000000141ED2280
extern uint8_t gabGlobalPalShifts[0x1E00];   // 0x0000000141ED0470
extern int gbGlobalPalShifts;   // 0x0000000141ED2270
extern uint8_t* gpBloodRemap;   // 0x0000000141ED2278

inline D2DataTablesSlotStrc* DATATBLS_GetDataTablesSlot(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return &g_aDataTables[nVersion];
}

// 0x00000001400C64D0
void PALSHIFT_AllocPalShiftEntries(uint8_t nVersion)
{
    D2DataTablesSlotStrc* pSlot = DATATBLS_GetDataTablesSlot(nVersion);

    int nSize = (DATATBLS_GetDataTablesSlot(nVersion))->pDataTables->nMonStatsTxtRecordCount * sizeof(D2PalShiftEntryStrc);
    D2PalShiftEntryStrc* pEntries = (D2PalShiftEntryStrc*)sub_0000000140BB4BD0()->Alloc(nSize, 16);
    gpPalShiftEntries = pEntries;
    memset(pEntries, 0, nSize);
    int nCount = pSlot->pDataTables->nMonStatsTxtRecordCount;
    for (int i = 0; i < nCount; ++i)
    {
        pEntries[i].nId = i;
    }
    gpPalShiftList = nullptr;

    D2ArchiveFileStrc* pFile = sub_00000001407C3200("Data\\Global\\Monsters\\RandTransforms.dat");
    if (pFile)
    {
        pFile->bUnk0x130 = false;
        size_t nRead = sizeof(gabGlobalPalShifts);
        pFile->Read(gabGlobalPalShifts, &nRead);
        pFile->GetArchive()->CloseFile(pFile);
        gbGlobalPalShifts = 1;
    }

    D2ArchiveFileStrc* pFile2 = sub_00000001407C3200("Data\\Global\\Monsters\\GreenBlood.dat");
    if (pFile2)
    {
        uint8_t* pBuffer = (uint8_t*)sub_0000000140BB4BD0()->Alloc(0x100, 16);
        gpBloodRemap = pBuffer;
        memset(pBuffer, 0, 0x100);
        size_t nRead = 0x100;
        pFile2->Read(pBuffer, &nRead);
        pFile2->GetArchive()->CloseFile(pFile2);
    }
}
