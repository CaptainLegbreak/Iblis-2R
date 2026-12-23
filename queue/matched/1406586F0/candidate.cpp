struct sub_00000001406AF190_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014173D468[];   // 0x000000014173D468

struct Object_140657A60;
Object_140657A60* sub_0000000140657A60(Object_140657A60* pThis, void* pArg1, void* pArg2);   // 0x0000000140657A60

// The 0x200-byte base object (built by 0x140657A60) extended with its own vtable and two settings.
struct Derived_1406586F0
{
    const void* pVtbl;                          // 0x000
    char unk0x008[0x200 - 0x8];
    int n200;                                   // 0x200
    int n204;                                   // 0x204
};

// 0x00000001406586F0
Derived_1406586F0* sub_00000001406586F0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406AF190_Heap*>((char*)&g_0000000141A87F18)->Alloc(sizeof(Derived_1406586F0), 4);
    if (pMemory)
    {
        Derived_1406586F0* pObject = (Derived_1406586F0*)pMemory;
        sub_0000000140657A60((Object_140657A60*)pObject, pFirst, pSecond);
        pObject->n200 = 3;
        pObject->pVtbl = g_000000014173D468;
        pObject->n204 = 5;
        return pObject;
    }
    return nullptr;
}
