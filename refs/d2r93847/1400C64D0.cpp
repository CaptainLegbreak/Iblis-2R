// Adapted from Iblis-Codex PALSHIFT_AllocPalShiftEntries (1.14d, Source/D2Client/Game/PalShift.cpp) and D2MOO (MIT).
// D2R narrows the monstats count (Fog NarrowCast.h), allocates through the allocator object and opens the files
// through the archive layer.
#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2PalShiftEntryStrc
{
    int _unk0x00;
    int nId;                                         // +0x04
    void* _unk0x08;
};

struct D2DataTablesStrc
{
    char _unk0x000[0xF60];
    size_t nMonStats;                                // +0xF60
};

struct D2ArchiveFileStrc
{
    char _unk0x000[0x130];
    unsigned char bFlag130;                          // +0x130
};

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

// PalShift.cpp's own globals: file statics (match.py follows them to 0x142A45738..0x142A475F0). Being static, the
// compiler knows the entry stores cannot change the pointer, so the loop reads it once.
static D2PalShiftEntryStrc* gpPalShiftEntries;
static void* gpPalShiftList;
static int gbGlobalPalShifts;
static unsigned char gabGlobalPalShifts[0x1E00];
static unsigned char* gpBloodRemap;

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the caller zero-extends the data set byte for each call (movzx ecx, dil)
void sub_00000001409FFE50(D2ArchiveFileStrc* pFile);   // 0x00000001409FFE50
D2ArchiveFileStrc* sub_0000000140A00C60(const char* szFileName, bool bAllowMissing);   // 0x0000000140A00C60
void sub_0000000140A00EC0(D2ArchiveFileStrc* pFile, void* pBuffer, unsigned int nSize, void* pRead);   // 0x0000000140A00EC0
DamageAllocator* FOG_GetAllocator();             // 0x00000001412063C0

extern "C" void* memset(void* pDest, int nValue, size_t nSize);
#pragma intrinsic(memset)

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

// 0x00000001400F8C40
void PALSHIFT_AllocPalShiftEntries(unsigned char nDataSet)
{
    const int nSize = NarrowCount<int>(DATATBLS_GetDataTables(nDataSet)->nMonStats) * (int)sizeof(D2PalShiftEntryStrc);
    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
    gpPalShiftEntries = static_cast<D2PalShiftEntryStrc*>(pfAlloc(pAllocator, nSize, 16));
    memset(gpPalShiftEntries, 0, nSize);

    const int nCount = NarrowCount<int>(DATATBLS_GetDataTables(nDataSet)->nMonStats);
    for (int i = 0; i < nCount; ++i)
    {
        gpPalShiftEntries[i].nId = i;
    }

    gpPalShiftList = nullptr;
    if (D2ArchiveFileStrc* pFile = sub_0000000140A00C60("Data\\Global\\Monsters\\RandTransforms.dat", true))
    {
        pFile->bFlag130 = 0;
        sub_0000000140A00EC0(pFile, gabGlobalPalShifts, 0x1E00, nullptr);
        sub_00000001409FFE50(pFile);
        gbGlobalPalShifts = 1;
    }

    if (D2ArchiveFileStrc* pFile = sub_0000000140A00C60("Data\\Global\\Monsters\\GreenBlood.dat", true))
    {
        DamageAllocator* pBloodAllocator = FOG_GetAllocator();
        void* (*pfBloodAlloc)(DamageAllocator*, size_t, size_t) = pBloodAllocator->pVTable->pfAlloc;
        gpBloodRemap = static_cast<unsigned char*>(pfBloodAlloc(pBloodAllocator, 0x100, 16));
        unsigned char* pBuffer = gpBloodRemap;
        memset(pBuffer, 0, 0x100);
        sub_0000000140A00EC0(pFile, pBuffer, 0x100, nullptr);
        sub_00000001409FFE50(pFile);
    }
}
