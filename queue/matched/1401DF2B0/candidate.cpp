struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417205A8[];         // 0x00000001417205A8

void* Object_14066E350(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066E350

struct Object_1401DF2B0
{
    const void* pVtbl;                          // 0x00
    char aBase[0x160];                          // 0x08
    int n168;                                   // 0x168
    int n16C;                                   // 0x16C
    int n170;                                   // 0x170
    int n174;                                   // 0x174
    int n178;                                   // 0x178
    int n17C;                                   // 0x17C
    int n180;                                   // 0x180
    int n184;                                   // 0x184
    int n188;                                   // 0x188
    char unk0x18C[0x198 - 0x18C];
};

// Allocates and constructs a 0x198-byte object from the shared allocator. Returns null on failure.
// 0x00000001401DF2B0
Object_1401DF2B0* sub_00000001401DF2B0(void* pUnused, void* pArg1, void* pArg2)
{
    Object_1401DF2B0* pObject = reinterpret_cast<Object_1401DF2B0*>(
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Alloc(0x198, 4));
    if (pObject)
    {
        Object_14066E350(pObject, pArg1, pArg2);
        pObject->n168 = 0;
        pObject->pVtbl = g_00000001417205A8;
        pObject->n16C = 0xFF;
        pObject->n170 = 0xFF;
        pObject->n174 = 0xFF;
        pObject->n178 = 0xFF;
        pObject->n17C = 0xFF;
        pObject->n180 = 0xFF;
        pObject->n184 = 0xFF;
        pObject->n188 = 0xFF;
        return pObject;
    }
    return nullptr;
}
