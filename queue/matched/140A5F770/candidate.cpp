struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef unsigned long long Size;

struct CharVector_140A60160
{
    char* pData;                            // 0x00
    Size nSize;                             // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bNotOwned : 1;                     // 0x10, set when the storage isn't the vector's own

    CharVector_140A60160() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    void Free();
    CharVector_140A60160& operator=(const CharVector_140A60160& tOther);
};

// 0x140A60160's body, in the unit because link-time code generation knew it keeps no pointer to its arguments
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
    IAllocator* pAllocator = ((IAllocator*)sub_0000000140BB4BD0());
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
// 0x0000000140A60160
__declspec(noinline) CharVector_140A60160* sub_0000000140A60160(CharVector_140A60160* pThis, const CharVector_140A60160* pOther)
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
                IAllocator* pAllocator = ((IAllocator*)sub_0000000140BB4BD0());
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

inline CharVector_140A60160& CharVector_140A60160::operator=(const CharVector_140A60160& tOther) { return *sub_0000000140A60160(this, &tOther); }
inline void CharVector_140A60160::Free()
{
    if (!bNotOwned)
    {
        char* pMemory = pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

template <class T>
struct Node_140A5F770
{
    Node_140A5F770* pRoot;                  // 0x00 (the head node keeps the root here)
    Node_140A5F770* pLeft;                  // 0x08
    Node_140A5F770* pRight;                 // 0x10
    char aUnk18[0x8];
    unsigned long long nKey;                // 0x20
    T tValue;                               // 0x28
};

template <class T>
struct Tree_140A5F770
{
    Node_140A5F770<T>* pRoot;               // 0x00
    char aUnk08[0x20];

    Node_140A5F770<T>* End() { return (Node_140A5F770<T>*)this; }
    Node_140A5F770<T>* Find(const unsigned long long& nKey)
    {
        Node_140A5F770<T>* pBest = End();
        for (Node_140A5F770<T>* pNode = pBest->pRoot; pNode; )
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

struct Table_140A5F770
{
    char aUnk00[0xC8];
    Tree_140A5F770<CharVector_140A60160> tTexts;   // 0xC8
    Tree_140A5F770<unsigned long long> tIds;       // 0xF0
};

struct Context_140A5F770
{
    char aUnk00[0x40];
    Table_140A5F770* pTable;                // 0x40
};

inline bool Get(CharVector_140A60160& tText, Table_140A5F770* pTable, const unsigned long long& nKey)
{
    Node_140A5F770<unsigned long long>* pId = pTable->tIds.Find(nKey);
    if (pId == pTable->tIds.End())
        return false;
    Node_140A5F770<CharVector_140A60160>* pText = pTable->tTexts.Find(pId->tValue);
    if (pText == pTable->tTexts.End())
        return false;
    sub_0000000140A60160(&tText, &pText->tValue);
    return true;
}

typedef void (*Callback_140A5F770)(const char* pData, int nSize);

// Finds the text the key leads to and, when there is one, passes a copy of it to the callback.
// 0x0000000140A5F770
void sub_0000000140A5F770(const unsigned long long* pKey, Callback_140A5F770 pfnCallback, Context_140A5F770* pContext)
{
    Table_140A5F770* pTable = pContext->pTable;
    CharVector_140A60160 tText;
    if (Get(tText, pTable, *pKey))
    {
        pfnCallback(tText.pData, (int)tText.nSize);
        tText.Free();
    }
    else
        tText.Free();
}
