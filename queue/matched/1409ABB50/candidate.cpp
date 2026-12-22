// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1409ABB50
{
    char ab000[0x160];                      // 0x000
    std::atomic<long> nRefs;                // 0x160
};
void sub_0000000140980E40(Object_1409ABB50* pObject);   // 0x0000000140980E40

// A counted pointer.
struct Pointer_1409ABB50
{
    Object_1409ABB50* pObject;                      // 0x00

    Pointer_1409ABB50(const Pointer_1409ABB50& o) : pObject(o.pObject)
    {
        if (pObject)
            pObject->nRefs.fetch_add(1);
    }
    Pointer_1409ABB50(Pointer_1409ABB50&& o) : pObject(o.pObject) { o.pObject = nullptr; }
    ~Pointer_1409ABB50()
    {
        if (pObject)
            sub_0000000140980E40(pObject);
    }
};

struct Entry_1409ABB50
{
    int nKey;                               // 0x00
    Pointer_1409ABB50 tValue;                       // 0x08

    Entry_1409ABB50(const int& nKey_, const Pointer_1409ABB50& tValue_) : nKey(nKey_), tValue(tValue_) {}
    Entry_1409ABB50(Entry_1409ABB50&& o) : nKey(o.nKey), tValue(static_cast<Pointer_1409ABB50&&>(o.tValue)) {}
};

struct Vector_1409ABB50
{
    Entry_1409ABB50* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1409ABB50* pNew = (Entry_1409ABB50*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1409ABB50), 0x10);
            Entry_1409ABB50* pOut = pNew;
            Entry_1409ABB50* pEnd = pData + nSize;
            for (Entry_1409ABB50* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1409ABB50(static_cast<Entry_1409ABB50&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1409ABB50* p = pData; p != pEnd; ++p)
                p->~Entry_1409ABB50();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_1409ABB50& EmplaceBack(const int& nKey, const Pointer_1409ABB50& tValue);
};

// Appends an element and returns it.
// 0x00000001409ABB50
Entry_1409ABB50& Vector_1409ABB50::EmplaceBack(const int& nKey, const Pointer_1409ABB50& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1409ABB50* pTo = pData + nSize;
    new (pTo) Entry_1409ABB50(nKey, tValue);
    ++nSize;
    return *pTo;
}
