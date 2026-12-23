struct Owner_1406D36E0;
void sub_00000001406D36E0(Owner_1406D36E0* pThis);   // 0x00000001406D36E0

struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

struct Element_1406D4DA0
{
    void* pUnknown00;
    unsigned char tOwner[0x2638];               // 0x08, destroyed by sub_00000001406D36E0
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1406D4DA0
{
    Element_1406D4DA0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Destroys every element, then frees the storage when the array owns it.
// 0x00000001406D4DA0
void sub_00000001406D4DA0(Array_1406D4DA0* pArray)
{
    Element_1406D4DA0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1406D4DA0* p = pArray->pData; p != pEnd; ++p)
        sub_00000001406D36E0(reinterpret_cast<Owner_1406D36E0*>(p->tOwner));
    if (!pArray->bNotOwned)
    {
        ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
