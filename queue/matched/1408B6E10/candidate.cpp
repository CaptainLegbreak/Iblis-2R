// iblis: std:c++17
#include <atomic>
// 0x00000001408B0C70  locks a weak reference and reads the referenced object's value (0 if it is gone)


struct sub_00000001408B0C70_RefCount
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;      // 0x10
    virtual void DeleteThis() = 0;   // 0x18
    std::atomic<int> nUses;             // 0x08
    std::atomic<int> nWeaks;            // 0x0C

    bool IncrefNz()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
            {
                return false;
            }
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
        return true;
    }
    void Decwref()
    {
        if (nWeaks.fetch_sub(1) - 1 == 0)
        {
            DeleteThis();
        }
    }
    void Decref()
    {
        if ((nUses.fetch_sub(1) - 1) == 0)
        {
            Destroy();
            Decwref();
        }
    }
};

struct sub_00000001408B0C70_Object
{
    char _unk0x00[0x8];
    int nValue;   // 0x08
};

struct sub_00000001408B0C70_Weak
{
    sub_00000001408B0C70_Object* pObject;     // 0x00
    sub_00000001408B0C70_RefCount* pRep;      // 0x08
};

// 0x00000001408B0C70
static __declspec(noinline) int sub_00000001408B0C70(sub_00000001408B0C70_Weak* pWeak)
{
    int nValue = 0;
    sub_00000001408B0C70_RefCount* pRep = pWeak->pRep;
    if (pRep && pRep->IncrefNz())
    {
        sub_00000001408B0C70_Object* pObject = pWeak->pObject;
        if (pObject)
        {
            nValue = pObject->nValue;
        }
        pRep->Decref();
    }
    return nValue;
}

struct Element_1408B6E10
{
    char aUnk00[0x40];
};
struct List_1408B6E10
{
    Element_1408B6E10* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    char aUnk10[0x418 - 0x10];
};
struct Pool_140536710
{
    void* pVtbl;                            // 0x00
    unsigned int** ppSparse;                // 0x08
    char aUnk10[0x38 - 0x10];
    List_1408B6E10* pDense;                  // 0x38

    static unsigned long long Page(const unsigned int nEntity) { return (nEntity & 0xFFFFF) / 256; }
    static unsigned long long Offset(const unsigned int nEntity) { return nEntity & 0xFF; }
    unsigned int Index(const unsigned int& nEntity) const { return ppSparse[Page(nEntity)][Offset(nEntity)]; }
    List_1408B6E10& Get(unsigned int nEntity)
    {
        return *(List_1408B6E10*)((char*)pDense + Index(nEntity) * sizeof(List_1408B6E10));
    }
};
struct Registry_140536710
{
    Pool_140536710& Assure();               // 0x0000000140536710
};

struct Handler_1408B6E10
{
    virtual void Slot0();
    virtual void Invoke(Element_1408B6E10* pElement, unsigned int* pEntity);
};
// A function object, held in place or, when the lowest bit is set, through a pointer.
struct Function_1408B6E10
{
    unsigned long long nTagged;             // 0x00

    __forceinline bool IsPointer() const { return *(const unsigned char*)&nTagged & 1; }
    __forceinline Handler_1408B6E10* Get()
    {
        return IsPointer() ? (Handler_1408B6E10*)(nTagged & ~1ull) : (Handler_1408B6E10*)this;
    }
};
struct IdNode_1408B6E10
{
    IdNode_1408B6E10* pNext;                 // 0x00
    unsigned int nId;                       // 0x08
    Function_1408B6E10 tFunction;            // 0x10
};
struct IdMap_1408B6E10
{
    unsigned long long nBuckets;            // 0x00
    IdNode_1408B6E10** pBuckets;             // 0x08

    __forceinline IdNode_1408B6E10* Find(unsigned int nId) const
    {
        if (!pBuckets)
            return nullptr;
        unsigned long long nHash = nId;
        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
        IdNode_1408B6E10** ppSlot = &pBuckets[nHash & (nBuckets - 1)];
        for (IdNode_1408B6E10* pNode = *ppSlot; pNode && nId != pNode->nId; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
extern char g_0000000141C1DBF0[];         // 0x0000000141C1DBF0

// Hands every entry of the entity's list to the handler registered for the entry's kind.
// 0x00000001408B6E10
void sub_00000001408B6E10(Registry_140536710* pRegistry, unsigned int nEntity)
{
    List_1408B6E10& tList = pRegistry->Assure().Get(nEntity);
    for (unsigned long long i = 0; i < tList.nCount; ++i)
    {
        Element_1408B6E10* pElement = &tList.pData[i];
        if (IdNode_1408B6E10* pNode = ((IdMap_1408B6E10*)g_0000000141C1DBF0)->Find(sub_00000001408B0C70((sub_00000001408B0C70_Weak*)pElement)))
        {
            if (pNode->tFunction.Get())
            {
                unsigned int nId = nEntity;
                pNode->tFunction.Get()->Invoke(pElement, &nId);
            }
        }
    }
}
