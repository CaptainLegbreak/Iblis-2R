#include <new>
struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Handle_1408C18B0
{
    void (*pfnRelease)(void* pObject);          // 0x00
    void* pObject;                              // 0x08

    Handle_1408C18B0(Handle_1408C18B0&& other) : pfnRelease(other.pfnRelease)
    {
        void* p = other.pObject;
        other.pObject = nullptr;
        pObject = p;
    }
    ~Handle_1408C18B0()
    {
        if (pObject)
            pfnRelease(pObject);
    }
};
struct Slot_1408C18B0
{
    void* p00;                                  // 0x00
    Handle_1408C18B0 tHandle;                   // 0x08
    Slot_1408C18B0(Slot_1408C18B0&& other) : p00(other.p00), tHandle(static_cast<Handle_1408C18B0&&>(other.tHandle)) {}
};

struct Array_1408C18B0
{
    Slot_1408C18B0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Slot_1408C18B0* begin() { return pData; }
    Slot_1408C18B0* end() { return pData + nCount; }
};

inline Slot_1408C18B0* Move_1409442C0(Slot_1408C18B0* pFirst, Slot_1408C18B0* pLast, Slot_1408C18B0* pOut)
{
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Slot_1408C18B0(static_cast<Slot_1408C18B0&&>(*pFirst));
    return pOut;
}
inline void Destroy_1409442C0(Slot_1408C18B0* pFirst, Slot_1408C18B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Slot_1408C18B0();
}
inline void DestroyN_1409442C0(Slot_1408C18B0* pFirst, unsigned long long n)
{
    Destroy_1409442C0(pFirst, pFirst + n);
}

// Grows the array to hold at least nNeeded elements, by nGrow at the least; false when there is no memory for it.
// 0x00000001409442C0
bool sub_00000001409442C0(Array_1408C18B0* pArray, unsigned long long nNeeded, unsigned long long nGrow)
{
    if (nNeeded > pArray->nCapacity)
    {
    unsigned long long nNew = pArray->nCapacity + nGrow;
    if (nNew < nNeeded)
        nNew = nNeeded;
    unsigned long long nBytes = nNew * sizeof(Slot_1408C18B0);
    Slot_1408C18B0* pNew = nBytes ? (Slot_1408C18B0*)g_0000000141E36910->Allocate(nBytes, 8) : nullptr;
    if (!pNew)
        return false;
    pArray->nCapacity = nNew;
    Move_1409442C0(pArray->pData, pArray->pData + pArray->nCount, pNew);
    Destroy_1409442C0(pArray->pData, pArray->pData + pArray->nCount);
    if (!pArray->bNotOwned)
    {
        void* pOld = pArray->pData;
        g_0000000141E36910->Free(pOld);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
    return true;
    }
    return true;
}
