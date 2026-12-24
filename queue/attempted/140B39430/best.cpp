#include <new>
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Array_140B31FB0;
void sub_0000000140B31FB0(Array_140B31FB0* pArray, unsigned int nMinCapacity);   // 0x0000000140B31FB0
struct Callback_B2CA70;
void sub_0000000140B36D60(Callback_B2CA70* pCounter, const char* szName, long long nValue, float fRatio);   // 0x0000000140B36D60

struct Span_140B39430
{
    unsigned int nOffset;
    unsigned int nSize;
};

struct Spans_140B39430
{
    void* pAllocator;                       // 0x00
    Span_140B39430* pData;                          // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    void Grow()
    {
        if (nSize == nCapacity)
            sub_0000000140B31FB0((Array_140B31FB0*)this, nSize + 1);
    }
    void Push(const Span_140B39430& t)
    {
        Span_140B39430& tTo = pData[nSize];
        tTo = t;
        nSize = nSize + 1;
    }
    void Add(const Span_140B39430& t)
    {
        Grow();
        Push(t);
    }
    void Add2(unsigned int nOffset, unsigned int nCount)
    {
        const Span_140B39430 t = { nOffset, nCount };
        Grow();
        Push(t);
    }
};

struct EncodedBlock_140B39430
{
    unsigned int nDecodedSize;              // 0x00
    unsigned int nEncodedSize;              // 0x04
    char pad_0008[0x10];

    Span_140B39430 At(unsigned int nOffset) const { return { nOffset, nEncodedSize }; }
};

struct EncodedHeader_140B39430
{
    char pad_0000[0x10];
    EncodedBlock_140B39430* pBlocks;                // 0x10
    unsigned int nBlocks;                   // 0x18

    // How many blocks there are up to the end of an encoded span; false when it doesn't start and end with a block.
    bool BlocksTo(unsigned int nOffset, unsigned int nSize, unsigned int& nCount) const
    {
        const unsigned int nEnd = nOffset + nSize;
        bool bFound = false;
        unsigned int nAt = nBlocks * sizeof(EncodedBlock_140B39430) + 12;
        for (unsigned int i = 0; i < nBlocks; ++i)
        {
            const EncodedBlock_140B39430* const pBlock = &pBlocks[i];
            const EncodedBlock_140B39430& tBlock = *pBlock;
            if (!bFound && nAt == nOffset)
                bFound = true;
            if (bFound && nAt + tBlock.nEncodedSize == nEnd)
                { nCount = i + 1; return true; }
            nAt += tBlock.nEncodedSize;
        }
        return false;
    }
};

struct EncodedFile_140B39430
{
    char pad_0000[0x20];
    EncodedHeader_140B39430* pHeader;               // 0x20
};

// A set of numbers chained through index lists.
struct NumberSet_140B39430
{
    unsigned int* pBuckets;                 // 0x00
    unsigned int* pEntries;                 // 0x08
    unsigned int* pNext;                    // 0x10
    void* pAllocator;                       // 0x18
    unsigned int nBuckets;                  // 0x20

    static unsigned int Hash(unsigned int nKey)
    {
        unsigned int h = nKey;
        h ^= h >> 16;
        h *= 0x85EBCA6B;
        h ^= h >> 13;
        h *= 0xC2B2AE35;
        h ^= h >> 16;
        return h;
    }
    bool Contains(unsigned int nKey) const
    {
        const unsigned int nHash = Hash(nKey);
        if (!pBuckets)
            return false;
        for (unsigned int n = pBuckets[nHash & (nBuckets - 1)]; n != 0xFFFFFFFF; n = pNext[n])
        {
            if (pEntries[n] == nKey)
                return true;
        }
        return false;
    }
};

struct Residency_140B39430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual bool Invalidate(const unsigned char* pKey, unsigned int nOffset, unsigned int nSize);   // 0x80
};

struct Tact_140B39430
{
    char pad_0000[0x2A8];
    char tCounter[0x750];                   // 0x2A8
    Residency_140B39430* pResidency;                // 0x9F8

    void Invalidate(const unsigned char* pKey, unsigned int nOffset, unsigned int nSize) { pResidency->Invalidate(pKey, nOffset, nSize); }
    void Invalidate(const unsigned char* pKey, unsigned int nOffset, const EncodedBlock_140B39430& t) { pResidency->Invalidate(pKey, nOffset, t.nEncodedSize); }
};

struct ReadOp_140B39430
{
    char pad_0000[0x10];
    Tact_140B39430* pTact;                          // 0x10
    char pad_0018[0x38];
    unsigned char nState;                   // 0x50
    char pad_0051[0x1B];
    unsigned char aEncodedKey[0x10];        // 0x6C
    char pad_007C[0x5C];
    EncodedFile_140B39430* pFile;                   // 0xD8
    unsigned int nFirstBlock;               // 0xE0
    Span_140B39430 tEncoded;                        // 0xE4
    char pad_00EC[0x0C];
    NumberSet_140B39430 tCorrupt;                   // 0xF8
    char pad_0120[0xC0];
    Spans_140B39430 tRepairs;                       // 0x1E0

    void Invalidate(unsigned int nOffset, unsigned int nSize) { pTact->pResidency->Invalidate(aEncodedKey, nOffset, nSize); }
};

// Lists the corrupt blocks of a read for repair.
// 0x0000000140B39430
unsigned char sub_0000000140B39430(ReadOp_140B39430* pThis)
{
    unsigned int nBlocks;
    if (!pThis->pFile->pHeader->BlocksTo(pThis->tEncoded.nOffset, pThis->tEncoded.nSize, nBlocks))
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Internal Error: repair e-span is expected to be aligned.");
        return 1;
    }
    unsigned int nOffset = pThis->nFirstBlock;
    for (unsigned int i = 0; i < nBlocks; ++i)
    {
        const EncodedBlock_140B39430& tBlock = pThis->pFile->pHeader->pBlocks[i];
        if (pThis->tCorrupt.Contains(i))
        {
            Span_140B39430 tSpan;
            tSpan.nSize = tBlock.nEncodedSize;
            tSpan.nOffset = nOffset;
            pThis->tRepairs.Add(tSpan);
            pThis->pTact->pResidency->Invalidate(pThis->aEncodedKey, (unsigned int)(unsigned long long)nOffset, tBlock.nEncodedSize);
        }
        nOffset += tBlock.nEncodedSize;
    }
    sub_0000000140B36D60((Callback_B2CA70*)pThis->pTact->tCounter, "read_file.repair.corrupt_blocks", pThis->tRepairs.nSize, 1.0f);
    pThis->nState = 9;
    return 0;
}
