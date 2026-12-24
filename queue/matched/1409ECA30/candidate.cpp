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

template <class T>
struct Node_1409ECA30
{
    Node_1409ECA30* pRoot;                  // 0x00 (the head node keeps the root here)
    Node_1409ECA30* pLeft;                  // 0x08
    Node_1409ECA30* pRight;                 // 0x10
    char aUnk18[0x8];
    unsigned long long nKey;                // 0x20
    T tValue;                               // 0x28
};

template <class T>
struct Tree_1409ECA30
{
    Node_1409ECA30<T>* pRoot;               // 0x00
    char aUnk08[0x20];

    Node_1409ECA30<T>* End() { return (Node_1409ECA30<T>*)this; }
    Node_1409ECA30<T>* Find(const unsigned long long& nKey)
    {
        Node_1409ECA30<T>* pBest = End();
        for (Node_1409ECA30<T>* pNode = pBest->pRoot; pNode; )
        {
            if (!(pNode->nKey < nKey))
            {
                pBest = pNode;
                pNode = pNode->pLeft;
            }
            else
            {
                pNode = pNode->pRight;
            }
        }
        if (pBest != End() && !(nKey < pBest->nKey))
            return pBest;
        return End();
    }
};

struct Table_1409ECA30
{
    char aUnk00[0xC8];
    Tree_1409ECA30<CharVector_1409ED420> tTexts;   // 0xC8
    Tree_1409ECA30<unsigned long long> tIds;       // 0xF0
};

struct Context_1409ECA30
{
    char aUnk00[0x40];
    Table_1409ECA30* pTable;                // 0x40
};

inline bool Get(CharVector_1409ED420& tText, Table_1409ECA30* pTable, const unsigned long long& nKey)
{
    Node_1409ECA30<unsigned long long>* pId = pTable->tIds.Find(nKey);
    if (pId == pTable->tIds.End())
        return false;
    Node_1409ECA30<CharVector_1409ED420>* pText = pTable->tTexts.Find(pId->tValue);
    if (pText == pTable->tTexts.End())
        return false;
    sub_00000001409ED420(&tText, &pText->tValue);
    return true;
}

typedef void (*Callback_1409ECA30)(const char* pData, int nSize);

// Finds the text the key leads to and, when there is one, passes a copy of it to the callback.
// 0x00000001409ECA30
void sub_00000001409ECA30(const unsigned long long* pKey, Callback_1409ECA30 pfnCallback, Context_1409ECA30* pContext)
{
    Table_1409ECA30* pTable = pContext->pTable;
    CharVector_1409ED420 tText;
    if (Get(tText, pTable, *pKey))
    {
        pfnCallback(tText.pData, (int)tText.nSize);
        tText.Free();
    }
    else
        tText.Free();
}
