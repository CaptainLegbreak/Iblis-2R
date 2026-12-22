#include <new>
struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

struct Handle_140933120
{
    void (*pfnRelease)(void* pObject);          // 0x00
    void* pObject;                              // 0x08

    Handle_140933120(Handle_140933120&& other) : pfnRelease(other.pfnRelease)
    {
        void* p = other.pObject;
        other.pObject = nullptr;
        pObject = p;
    }
    ~Handle_140933120()
    {
        if (pObject)
            pfnRelease(pObject);
    }
};
struct Slot_140933120
{
    void* p00;                                  // 0x00
    Handle_140933120 tHandle;                   // 0x08
    Slot_140933120(Slot_140933120&& other) : p00(other.p00), tHandle(static_cast<Handle_140933120&&>(other.tHandle)) {}
};

struct Array_140933120
{
    Slot_140933120* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Slot_140933120* begin() { return pData; }
    Slot_140933120* end() { return pData + nCount; }
};

inline Slot_140933120* Move_1409B6F10(Slot_140933120* pFirst, Slot_140933120* pLast, Slot_140933120* pOut)
{
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Slot_140933120(static_cast<Slot_140933120&&>(*pFirst));
    return pOut;
}
inline void Destroy_1409B6F10(Slot_140933120* pFirst, Slot_140933120* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Slot_140933120();
}
inline void DestroyN_1409B6F10(Slot_140933120* pFirst, unsigned long long n)
{
    Destroy_1409B6F10(pFirst, pFirst + n);
}

// Grows the array to hold at least nNeeded elements, by nGrow at the least; false when there is no memory for it.
// 0x00000001409B6F10
bool sub_00000001409B6F10(Array_140933120* pArray, unsigned long long nNeeded, unsigned long long nGrow)
{
    if (nNeeded > pArray->nCapacity)
    {
    unsigned long long nNew = pArray->nCapacity + nGrow;
    if (nNew < nNeeded)
        nNew = nNeeded;
    unsigned long long nBytes = nNew * sizeof(Slot_140933120);
    Slot_140933120* pNew = nBytes ? (Slot_140933120*)g_0000000141F25B80->Allocate(nBytes, 8) : nullptr;
    if (!pNew)
        return false;
    pArray->nCapacity = nNew;
    Move_1409B6F10(pArray->pData, pArray->pData + pArray->nCount, pNew);
    Destroy_1409B6F10(pArray->pData, pArray->pData + pArray->nCount);
    if (!pArray->bNotOwned)
    {
        void* pOld = pArray->pData;
        g_0000000141F25B80->Free(pOld);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
    return true;
    }
    return true;
}
