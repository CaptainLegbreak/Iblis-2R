// iblis: std:c++17
#include <atomic>
// 0x0000000140922260  locks a weak reference and reads the referenced object's value (0 if it is gone)


struct sub_0000000140922260_RefCount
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

struct sub_0000000140922260_Object
{
    char _unk0x00[0x8];
    int nValue;   // 0x08
};

struct sub_0000000140922260_Weak
{
    sub_0000000140922260_Object* pObject;     // 0x00
    sub_0000000140922260_RefCount* pRep;      // 0x08
};

// 0x0000000140922260
static __declspec(noinline) int sub_0000000140922260(sub_0000000140922260_Weak* pWeak)
{
    int nValue = 0;
    sub_0000000140922260_RefCount* pRep = pWeak->pRep;
    if (pRep && pRep->IncrefNz())
    {
        sub_0000000140922260_Object* pObject = pWeak->pObject;
        if (pObject)
        {
            nValue = pObject->nValue;
        }
        pRep->Decref();
    }
    return nValue;
}

struct Element_1409283E0
{
    char aUnk00[0x40];
};
struct List_1409283E0
{
    Element_1409283E0* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    char aUnk10[0x418 - 0x10];
};
struct Pool_1405A5040
{
    void* pVtbl;                            // 0x00
    unsigned int** ppSparse;                // 0x08
    char aUnk10[0x38 - 0x10];
    List_1409283E0* pDense;                  // 0x38

    static unsigned long long Page(const unsigned int nEntity) { return (nEntity & 0xFFFFF) / 256; }
    static unsigned long long Offset(const unsigned int nEntity) { return nEntity & 0xFF; }
    unsigned int Index(const unsigned int& nEntity) const { return ppSparse[Page(nEntity)][Offset(nEntity)]; }
    List_1409283E0& Get(unsigned int nEntity)
    {
        return *(List_1409283E0*)((char*)pDense + Index(nEntity) * sizeof(List_1409283E0));
    }
};
struct Registry_1405A5040
{
    Pool_1405A5040& Assure();               // 0x00000001405A5040
};

struct Handler_1409283E0
{
    virtual void Slot0();
    virtual void Invoke(Element_1409283E0* pElement, unsigned int* pEntity);
};
// A function object, held in place or, when the lowest bit is set, through a pointer.
struct Function_1409283E0
{
    unsigned long long nTagged;             // 0x00

    __forceinline bool IsPointer() const { return *(const unsigned char*)&nTagged & 1; }
    __forceinline Handler_1409283E0* Get()
    {
        return IsPointer() ? (Handler_1409283E0*)(nTagged & ~1ull) : (Handler_1409283E0*)this;
    }
};
struct IdNode_1409283E0
{
    IdNode_1409283E0* pNext;                 // 0x00
    unsigned int nId;                       // 0x08
    Function_1409283E0 tFunction;            // 0x10
};
struct IdMap_1409283E0
{
    unsigned long long nBuckets;            // 0x00
    IdNode_1409283E0** pBuckets;             // 0x08

    __forceinline IdNode_1409283E0* Find(unsigned int nId) const
    {
        if (!pBuckets)
            return nullptr;
        unsigned long long nHash = nId;
        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
        IdNode_1409283E0** ppSlot = &pBuckets[nHash & (nBuckets - 1)];
        for (IdNode_1409283E0* pNode = *ppSlot; pNode && nId != pNode->nId; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
extern char g_0000000141D0CDC0[];         // 0x0000000141D0CDC0

// Hands every entry of the entity's list to the handler registered for the entry's kind.
// 0x00000001409283E0
void sub_00000001409283E0(Registry_1405A5040* pRegistry, unsigned int nEntity)
{
    List_1409283E0& tList = pRegistry->Assure().Get(nEntity);
    for (unsigned long long i = 0; i < tList.nCount; ++i)
    {
        Element_1409283E0* pElement = &tList.pData[i];
        if (IdNode_1409283E0* pNode = ((IdMap_1409283E0*)g_0000000141D0CDC0)->Find(sub_0000000140922260((sub_0000000140922260_Weak*)pElement)))
        {
            if (pNode->tFunction.Get())
            {
                unsigned int nId = nEntity;
                pNode->tFunction.Get()->Invoke(pElement, &nId);
            }
        }
    }
}
