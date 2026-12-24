struct sub_0000000140642780_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
extern const char g_0000000141650D20[];   // 0x0000000141650D20

struct Object_1405EC5A0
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

// 0x00000001405EC5A0
Object_1405EC5A0* sub_00000001405EC5A0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_0000000140642780_Heap*>((char*)&g_0000000141998D18)->Alloc(0x1B0, 4);
    if (pMemory)
    {
        Object_1405EC5A0* pObject = (Object_1405EC5A0*)pMemory;
        Object_1405FEA10(pMemory, pFirst, pSecond);
        pObject->pVtbl = g_0000000141650D20;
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
