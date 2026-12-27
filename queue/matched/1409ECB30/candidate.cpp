struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef unsigned long long Size;

struct CharVector_1409ED420
{
    char* pData;                            // 0x00
    Size nSize;                             // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bNotOwned : 1;                     // 0x10, set when the storage isn't the vector's own

    CharVector_1409ED420() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    void Free();
    CharVector_1409ED420& operator=(const CharVector_1409ED420& tOther);
};

// 0x1409ED420's body, in the unit because link-time code generation knew it keeps no pointer to its arguments
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
namespace {

struct IAllocator;
struct IAllocatorVTable
{
    void (*pfReserved0)(IAllocator*);
    void* (*pfAlloc)(IAllocator* pThis, Size nSize, Size nAlign);
    void (*pfReserved[2])(IAllocator*);
    void (*pfFree)(IAllocator* pThis, void* pMemory);
};
struct IAllocator
{
    const IAllocatorVTable* pVtbl;
};


// Allocates storage from the game's allocator.
inline void* Allocate(Size nSize)
{
    IAllocator* pAllocator = ((IAllocator*)sub_0000000140B3AC60());
    auto pfAlloc = pAllocator->pVtbl->pfAlloc;
    return pfAlloc(pAllocator, nSize, 0x10);
}

// Copies [pFirst, pLast) over existing characters and returns the end of the copy.
inline char* CopyRange(const char* pFirst, const char* pLast, char* pDest)
{
    Size nCount = pLast - pFirst;
    memcpy(pDest, pFirst, nCount);
    return pDest + nCount;
}

// Constructs copies of [pFirst, pLast) in uninitialised storage at pDest.
inline void ConstructRange(const char* pFirst, const char* pLast, char* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// Copy-assigns a character vector.
// 0x00000001409ED420
__declspec(noinline) CharVector_1409ED420* sub_00000001409ED420(CharVector_1409ED420* pThis, const CharVector_1409ED420* pOther)
{
    if (pThis != pOther)
    {
        if (pOther->nSize <= pThis->nSize)
        {
            CopyRange(pOther->pData, pOther->pData + pOther->nSize, pThis->pData);
            pThis->nSize = pOther->nSize;
        }
        else if (pOther->nSize <= pThis->nCapacity)
        {
            char* pData = pThis->pData;
            Size nOldSize = pThis->nSize;
            memcpy(pData, pOther->pData, nOldSize);
            ConstructRange(pOther->pData + pThis->nSize, pOther->pData + pOther->nSize, pData + nOldSize);
            pThis->nSize = pOther->nSize;
        }
        else
        {
            if (!pThis->bNotOwned)
            {
                void* pMemory = pThis->pData;
                IAllocator* pAllocator = ((IAllocator*)sub_0000000140B3AC60());
                pAllocator->pVtbl->pfFree(pAllocator, pMemory);
                pThis->pData = nullptr;
            }
            char* pNewData = (char*)Allocate(pOther->nSize);
            ConstructRange(pOther->pData, pOther->pData + pOther->nSize, pNewData);
            pThis->nSize = pOther->nSize;
            pThis->nCapacity = pOther->nSize;
            pThis->bNotOwned = false;
            pThis->pData = pNewData;
        }
    }
    return pThis;
}
}

inline CharVector_1409ED420& CharVector_1409ED420::operator=(const CharVector_1409ED420& tOther) { return *sub_00000001409ED420(this, &tOther); }
inline void CharVector_1409ED420::Free()
{
    if (!bNotOwned)
    {
        char* pMemory = pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

// The next character of a text, as an unsigned value
inline unsigned char Next_1409ECB30(const char*& p) { return *p++; }
// Orders two texts by their characters, as strcmp does.
inline int CompareText_1409ECB30(const char* szFirst, const char* szSecond)
{
    int nFirst = Next_1409ECB30(szFirst);
    int nSecond = Next_1409ECB30(szSecond);
    while (nFirst && nFirst == nSecond)
    {
        nFirst = Next_1409ECB30(szFirst);
        nSecond = Next_1409ECB30(szSecond);
    }
    return nFirst - nSecond;
}

// The name a shader's source debug data goes by
struct SourceName_1409ECB30
{
    char szName[0x80];
};
inline bool operator<(const SourceName_1409ECB30& tLeft, const SourceName_1409ECB30& tRight) { return CompareText_1409ECB30(tLeft.szName, tRight.szName) < 0; }

struct Node_1409ECB30
{
    Node_1409ECB30* pRoot;                  // 0x00 (the head node keeps the root here)
    Node_1409ECB30* pLeft;                  // 0x08
    Node_1409ECB30* pRight;                 // 0x10
    char aUnk18[0x8];
    SourceName_1409ECB30 tKey;              // 0x20
    CharVector_1409ED420 tValue;      // 0xA0
};

struct Tree_1409ECB30
{
    Node_1409ECB30* pRoot;                  // 0x00
    char aUnk08[0x20];

    Node_1409ECB30* End() { return (Node_1409ECB30*)this; }
    Node_1409ECB30* Find(const SourceName_1409ECB30& tKey)
    {
        Node_1409ECB30* pBest = End();
        for (Node_1409ECB30* pNode = pBest->pRoot; pNode; )
        {
            if (!(pNode->tKey < tKey))
            {
                pBest = pNode;
                pNode = pNode->pLeft;
            }
            else
            {
                pNode = pNode->pRight;
            }
        }
        if (pBest != End() && !(tKey < pBest->tKey))
            return pBest;
        return End();
    }
};

struct Table_1409ECB30
{
    char aUnk00[0x118];
    Tree_1409ECB30 tSources;                // 0x118
};

struct Context_1409ECB30
{
    char aUnk00[0x40];
    Table_1409ECB30* pTable;                // 0x40
};

inline bool Get(CharVector_1409ED420& tText, Table_1409ECB30* pTable, const SourceName_1409ECB30& tKey)
{
    Node_1409ECB30* pText = pTable->tSources.Find(tKey);
    if (pText == pTable->tSources.End())
        return false;
    sub_00000001409ED420(&tText, &pText->tValue);
    return true;
}

typedef void (*Callback_1409ECB30)(const char* pData, int nSize);

// Finds the source debug data kept under the name and, when there is some, passes a copy of it to the callback.
// 0x00000001409ECB30
void sub_00000001409ECB30(const SourceName_1409ECB30* pName, Callback_1409ECB30 pfnCallback, Context_1409ECB30* pContext)
{
    CharVector_1409ED420 tText;
    if (Get(tText, pContext->pTable, *pName))
    {
        pfnCallback(tText.pData, (int)tText.nSize);
        tText.Free();
    }
    else
        tText.Free();
}
