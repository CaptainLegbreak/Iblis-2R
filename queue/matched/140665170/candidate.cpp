struct Owner_140663960;
void sub_0000000140663960(Owner_140663960* pThis);   // 0x0000000140663960

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Element_140665170
{
    void* pUnknown00;
    unsigned char tOwner[0x2638];               // 0x08, destroyed by sub_0000000140663960
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140665170
{
    Element_140665170* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140665170
void sub_0000000140665170(Array_140665170* pArray)
{
    Element_140665170* pEnd = pArray->pData + pArray->nCount;
    for (Element_140665170* p = pArray->pData; p != pEnd; ++p)
        sub_0000000140663960(reinterpret_cast<Owner_140663960*>(p->tOwner));
    if (!pArray->bNotOwned)
    {
        (&g_0000000141998D18)->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
