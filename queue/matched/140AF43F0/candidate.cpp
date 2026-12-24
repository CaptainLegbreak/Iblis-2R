struct Pool_140AF43F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// Where a readable stretch of the data begins (+1) or ends (-1).
struct Mark_140AF43F0
{
    const char* p;                          // 0x00
    int nDepth;                             // 0x08

    Mark_140AF43F0();                       // 0x00000001402EACE0
};
// iblis: differs the mark's constructor; its own definition names the three words it clears

struct Data_140AF43F0
{
    const char* p;                          // 0x00
    unsigned int nSize;                     // 0x08

    __forceinline Data_140AF43F0() : p(nullptr), nSize(0) {}
};

struct KeyState_140AFA050
{
    Pool_140AF43F0* pPool;                  // 0x00
    void* p08;                              // 0x08
    bool bFound;                            // 0x10
    unsigned long long aData[2];            // 0x18
    Mark_140AF43F0 aInline[16];             // 0x28
    Mark_140AF43F0* pMarks;                 // 0x128
    unsigned int nMarks;                    // 0x130
    unsigned int nCapacity;                 // 0x134

    __forceinline KeyState_140AFA050(Pool_140AF43F0* a, void* b) : pPool(a), p08(b), bFound(false), aData(), pMarks(aInline), nMarks(0), nCapacity(16) {}
    __forceinline ~KeyState_140AFA050()
    {
        if (pMarks != aInline && pMarks)
            pPool->Free((char*)pMarks - 8);
    }
    const char* Text() const { return (const char*)aData[0]; }
    unsigned int Size() const { return (unsigned int)aData[1]; }
};
struct Key_140AF42E0
{
    unsigned char aKey[9];                  // 0x00
};
struct Index_140AF42E0
{
    Pool_140AF43F0* pPool;                  // 0x00
    void* p08;                              // 0x08

    void sub_0000000140AF5D00(const Key_140AF42E0* pKey, KeyState_140AFA050* pState, unsigned int* pPage, unsigned int* pSlot);   // 0x0000000140AF5D00
};
struct Range_140AF43F0
{
    unsigned long long nOffset;             // 0x00
    unsigned int nSize;                     // 0x08, all ones for the rest
};
struct Piece_140AF43F0
{
    const char* p;                          // 0x00
    unsigned int nSize;                     // 0x08
};
struct Whole_140AF43F0
{
    unsigned long long aData[2];
};

static __forceinline int Check(const KeyState_140AFA050& tState, const Piece_140AF43F0* pPiece)
{
    const char* p = pPiece->p;
    const char* pEnd = p + pPiece->nSize;
    int nDepth = 0;
    const Mark_140AF43F0* pLast = tState.pMarks + tState.nMarks;
    for (const Mark_140AF43F0* pMark = tState.pMarks; pMark != pLast; ++pMark)
    {
        if (pMark->p > p)
        {
            if (nDepth > 0 && pMark->p >= pEnd)
                return 0;
            return 3;
        }
        nDepth += pMark->nDepth;
    }
    return 3;
}

static __forceinline bool Clip(const Range_140AF43F0* pRange, const char* pData, unsigned int nTotal, Piece_140AF43F0* pPiece)
{
    const unsigned long long nOffset = pRange->nOffset;
    if (nOffset > nTotal)
        return false;
    unsigned int nSize = pRange->nSize;
    if (nSize == 0xFFFFFFFF)
        nSize = nTotal - (unsigned int)nOffset;
    if (nSize + nOffset > nTotal)
        return false;
    pPiece->nSize = nSize;
    pPiece->p = pData + nOffset;
    return true;
}

// Finds a key's data and the part of it that a range asks for, and checks that the part is readable.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x0000000140AF43F0
unsigned int sub_0000000140AF43F0(Index_140AF42E0* pIndex, const Key_140AF42E0* pKey, const Range_140AF43F0* pRange, Piece_140AF43F0* pPiece, Whole_140AF43F0* pWhole)
{
    ParamHold<const Key_140AF42E0*> t_pKey(pKey);
    KeyState_140AFA050 tState(pIndex->pPool, pIndex->p08);
    pIndex->sub_0000000140AF5D00(t_pKey.v, &tState, nullptr, nullptr);
    if (!tState.bFound)
        return 2;
    if (!Clip(pRange, tState.Text(), tState.Size(), pPiece))
        return 4;
    if (pPiece->nSize != 0)
    {
        const int nResult = Check(tState, pPiece);
        if (nResult != 0)
            return nResult;
    }
    if (pWhole)
        *pWhole = *(const Whole_140AF43F0*)tState.aData;
    return 0;
}
