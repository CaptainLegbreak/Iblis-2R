struct sub_00000001406B1F40_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
extern const char g_000000014173D998[];   // 0x000000014173D998

struct Object_14065BEF0
{
    const void* pVtbl;
    char pad08[0x48];
    bool b50;
    bool b51;
    char pad52[0x36];
    int n88;
    char pad8C[0xDC];
    bool b168;
    unsigned long long n170;
    unsigned long long n178;
    bool b180;
    unsigned long long n188;
    unsigned long long n190;
    unsigned long long n198;
    unsigned long long n1A0;
    bool b1A8;
};

// 0x000000014065BEF0
Object_14065BEF0* sub_000000014065BEF0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B1F40_Heap*>((char*)&g_0000000141A87F18)->Alloc(0x1B0, 4);
    if (pMemory)
    {
        Object_14065BEF0* pObject = (Object_14065BEF0*)pMemory;
        Object_14066E350(pMemory, pFirst, pSecond);
        pObject->pVtbl = g_000000014173D998;
        pObject->b50 = true;
        pObject->b51 = true;
        pObject->b168 = false;
        pObject->n170 = 0;
        pObject->n178 = 0;
        pObject->b180 = true;
        pObject->n188 = 0;
        pObject->n190 = 0;
        pObject->n198 = 0;
        pObject->n1A0 = 0;
        pObject->b1A8 = false;
        pObject->n88 = 0x7FFFFFFB;
        return pObject;
    }
    return nullptr;
}
