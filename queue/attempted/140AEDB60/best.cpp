// iblis: std:c++17
extern "C" void _mm_mfence(void);
#pragma intrinsic(_mm_mfence)
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)
extern "C" void* memset(void* p, int n, unsigned long long c);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId(void);
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

inline void SetOffset(int* pOffset, const void* p) { *pOffset = (int)((const char*)p - (const char*)pOffset); }
struct RelativeArray_140AF9620
{
    int nOffset;                   // self-relative offset to the first element

    int* Get() { return (int*)((char*)this + nOffset); }
    int& operator[](unsigned long long nIndex) { return Get()[nIndex]; }
    void Set(int* p) { nOffset = (int)((char*)p - (char*)this); }
    int* begin() { return Get(); }
    int* At(unsigned int n) { return Get() + n; }
    int* At2(unsigned long long n) { return (int*)((char*)Get() + n); }
    void operator=(int* p) { nOffset = (int)((char*)p - (char*)this); }
};
struct Table_140AF9620
{
    int nReady;                    // 0x00
    int nActive;                   // 0x04: set and not in state 2
    int nUsed;                     // 0x08: set
    unsigned int nSkip;            // 0x0C: slot cleared first
    unsigned long long nJoins;     // 0x10: how many processes ever joined
    unsigned int nCount;           // 0x18
    RelativeArray_140AF9620 tValues;   // 0x1C
    unsigned int nStates;          // 0x20
    RelativeArray_140AF9620 tStates;   // 0x24
    int aData[1];                  // 0x28

    RelativeArray_140AF9620& Values() { return tValues; }
    RelativeArray_140AF9620* States() { return &tStates; }
};
void sub_0000000140AF9620(Table_140AF9620* pTable);   // 0x0000000140AF9620

inline unsigned int LowestBit_140AEDB60(unsigned int nMask)
{
    unsigned long nIndex;
    _BitScanForward(&nIndex, nMask);
    return nIndex;
}
// The start of the shared memory: which parts it has, and where each of them is.
struct Header_140AEDB60
{
    int nVersion;                           // 0x000
    char a004[0x14C];
    unsigned int nFlags;                    // 0x150
    unsigned int nParts;                    // 0x154: one bit to a part
    unsigned int aSizes[32];                // 0x158
    unsigned int aOffsets[32];              // 0x1D8

    bool HasPart(unsigned int nPart) const { return nVersion != 4 && (nFlags & 2) && (nParts & nPart); }
    unsigned int PartSize(unsigned int nPart) const { return aSizes[LowestBit_140AEDB60(nPart)]; }
    void* Part(unsigned int nPart) { return (char*)this + aOffsets[LowestBit_140AEDB60(nPart)]; }
};
struct Owner_140AEDB60
{
    char a00[0x38];
    int nState;                             // 0x38
    char a3C[0x24];
    Header_140AEDB60* pHeader;              // 0x60
    char a68[8];
    unsigned long long nJoin;               // 0x70
    int nSlot;                              // 0x78
};
inline void Clear(RelativeArray_140AF9620* pArray, unsigned int nCount)
{
    int* const pEnd = pArray->Get() + nCount;
    for (int* p = pArray->Get(); p != pEnd; ++p)
        *p = 0;
}
inline void Clear(RelativeArray_140AF9620& tArray, unsigned int nCount)
{
    for (int *p = tArray.Get(), *pEnd = tArray.Get() + nCount; p != pEnd; ++p)
        *p = 0;
}
// Lays the table out in the memory it was given and clears the process numbers.
inline void Create_140AEDB60(Table_140AF9620* pTable, unsigned int nSize)
{
    int* const pData = pTable->aData;
    const unsigned int nCount = (nSize - (unsigned int)((char*)pData - (char*)pTable)) / 8;
    pTable->nCount = nCount;
    pTable->nStates = nCount;
    pTable->tValues.Set(pData);
    pTable->tStates.Set(pData + nCount);
    Clear(pTable->Values(), nCount);
    pTable->nReady = 1;
}
// Takes the first free slot of the table for this process; fails when there is none.
inline bool Join_140AEDB60(Table_140AF9620* pTable, int nState, unsigned long long* pJoin, int* pSlot)
{
    if (pTable->nReady == 2)
        sub_0000000140AF9620(pTable);
    if ((unsigned int)pTable->nUsed >= pTable->nCount)
        return false;
    const unsigned long nProcess = GetCurrentProcessId();
    unsigned int i = 0;
    while (i < pTable->nCount && pTable->tValues[i] != 0)
        ++i;
    if (i == pTable->nCount)
        return false;
    pTable->nSkip = i;
    _mm_mfence();
    pTable->nReady = 2;
    _mm_mfence();
    ++pTable->nUsed;
    _mm_mfence();
    {
        const unsigned long long n = i;
        const unsigned long long o = n * 4;
        pTable->tValues[n] = nProcess;
        *pTable->tStates.At2(o) = nState;
    }
    _mm_mfence();
    if (nState != 2)
        ++pTable->nActive;
    ++pTable->nJoins;
    *pSlot = i;
    *pJoin = pTable->nJoins;
    _mm_mfence();
    pTable->nReady = 1;
    _mm_mfence();
    return true;
}

// Enters this process in the table of those that have the storage open, and gives how many there are.
// 0x0000000140AEDB60
int sub_0000000140AEDB60(Owner_140AEDB60* pOwner, unsigned int* pProcesses)
{
    Header_140AEDB60* const pHeader = pOwner->pHeader;
    pOwner->nSlot = -1;
    if (!pHeader->HasPart(1))
        return 0;
    Table_140AF9620* const pTable = (Table_140AF9620*)pHeader->Part(1);
    const unsigned int nSize = pHeader->PartSize(1);
    if (pTable->nReady != 1 && pTable->nReady != 2)
        Create_140AEDB60(pTable, nSize);
    *pProcesses = 0;
    if (!Join_140AEDB60(pTable, pOwner->nState, &pOwner->nJoin, &pOwner->nSlot))
    {
        sub_0000000140B57020("casc", 4, "<>", 0, "The maximum number of casc process has been bound to the current container.");
        return 11;
    }
    *pProcesses = pTable->nUsed;
    return 0;
}
