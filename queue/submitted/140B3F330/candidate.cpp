// Splits a 16-byte key into its location: the upper eight bytes, read big-endian, give the table index (shift and
// mask), and that table's entry gives the two sub-fields and the two masked values (the first scaled). Returns 0, or
// 6 when the index is not ready or the table index is out of range.
extern "C" unsigned long long _byteswap_uint64(unsigned long long nValue);
#pragma intrinsic(_byteswap_uint64)

struct Key_140B3F330
{
    unsigned char aBytes[16];               // 0x00
};

struct Entry_140B3F330
{
    char _unk0x00[4];
    unsigned int nScale;                    // 0x04
    char _unk0x08[0x18];
    unsigned long long nShiftA;             // 0x20
    unsigned long long nShiftB;             // 0x28
    unsigned long long nMaskA;              // 0x30
    unsigned long long nMaskB;              // 0x38
    unsigned long long nMaskC;              // 0x40
    unsigned long long nMaskD;              // 0x48
};

struct Index_140B3F330
{
    char _unk0x00[0xC];
    volatile bool bReady;                   // 0x0C (an atomic flag: read with a plain load into a register)
    char _unk0x0D[3];
    unsigned long long nShift;              // 0x10
    unsigned long long nMask;               // 0x18
    char _unk0x20[0x88];
    unsigned int nEntries;                  // 0xA8
    char _unk0xAC[4];
    Entry_140B3F330* pEntries;              // 0xB0
};

struct Location_140B3F330
{
    unsigned long long nTable;              // 0x00
    unsigned long long nFieldA;             // 0x08
    unsigned long long nFieldB;             // 0x10
    unsigned long long nOffset;             // 0x18
    unsigned long long nValue;              // 0x20
};

struct Store_140B3F330
{
    char _unk0x00[0xA8];
    Index_140B3F330* pIndex;                // 0xA8

    unsigned char Locate(Key_140B3F330 tKey, Location_140B3F330* pLocation);
};

// 0x0000000140B3F330
unsigned char Store_140B3F330::Locate(Key_140B3F330 tKey, Location_140B3F330* pLocation)
{
    Key_140B3F330 tCopy = tKey;
    Index_140B3F330* pIdx = pIndex;
    if (!pIdx || !pIdx->bReady)
        return 6;
    unsigned long long nKey = _byteswap_uint64(*(unsigned long long*)(tCopy.aBytes + 8));
    unsigned long long nTable = (nKey >> pIdx->nShift) & pIdx->nMask;
    if (nTable > 0xFFFFFFFF || nTable >= pIdx->nEntries)
        return 6;
    unsigned long long nIndex = (unsigned int)nTable;
    const Entry_140B3F330& tEntry = pIdx->pEntries[nIndex];
    unsigned long long nFieldA = (nKey >> tEntry.nShiftA) & tEntry.nMaskA;
    unsigned long long nFieldB = (nKey >> tEntry.nShiftB) & tEntry.nMaskB;
    unsigned long long nOffset = (nKey & tEntry.nMaskC) * tEntry.nScale;
    unsigned long long nValue = nKey & tEntry.nMaskD;
    pLocation->nTable = nIndex;
    pLocation->nFieldA = nFieldA;
    pLocation->nFieldB = nFieldB;
    pLocation->nOffset = nOffset;
    pLocation->nValue = nValue;
    return 0;
}
