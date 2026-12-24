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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140938F00
{
    char ab000[0x160];                      // 0x000
    std::atomic<long> nRefs;                // 0x160
};
void sub_000000014090E2A0(Object_140938F00* pObject);   // 0x000000014090E2A0

// A counted pointer.
struct Pointer_140938F00
{
    Object_140938F00* pObject;                      // 0x00

    Pointer_140938F00(const Pointer_140938F00& o) : pObject(o.pObject)
    {
        if (pObject)
            pObject->nRefs.fetch_add(1);
    }
    Pointer_140938F00(Pointer_140938F00&& o) : pObject(o.pObject) { o.pObject = nullptr; }
    ~Pointer_140938F00()
    {
        if (pObject)
            sub_000000014090E2A0(pObject);
    }
};

struct Entry_140938F00
{
    int nKey;                               // 0x00
    Pointer_140938F00 tValue;                       // 0x08

    Entry_140938F00(const int& nKey_, const Pointer_140938F00& tValue_) : nKey(nKey_), tValue(tValue_) {}
    Entry_140938F00(Entry_140938F00&& o) : nKey(o.nKey), tValue(static_cast<Pointer_140938F00&&>(o.tValue)) {}
};

struct Vector_140938F00
{
    Entry_140938F00* pData;                         // 0x00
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
            Entry_140938F00* pNew = (Entry_140938F00*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140938F00), 0x10);
            Entry_140938F00* pOut = pNew;
            Entry_140938F00* pEnd = pData + nSize;
            for (Entry_140938F00* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140938F00(static_cast<Entry_140938F00&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140938F00* p = pData; p != pEnd; ++p)
                p->~Entry_140938F00();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140938F00& EmplaceBack(const int& nKey, const Pointer_140938F00& tValue);
};

// Appends an element and returns it.
// 0x0000000140938F00
Entry_140938F00& Vector_140938F00::EmplaceBack(const int& nKey, const Pointer_140938F00& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140938F00* pTo = pData + nSize;
    new (pTo) Entry_140938F00(nKey, tValue);
    ++nSize;
    return *pTo;
}
