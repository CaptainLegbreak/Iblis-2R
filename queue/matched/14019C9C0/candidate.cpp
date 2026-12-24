struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141634358[];         // 0x0000000141634358

void* Object_1405FEA10(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001405FEA10

struct Object_14019C9C0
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
// 0x000000014019C9C0
Object_14019C9C0* sub_000000014019C9C0(void* pUnused, void* pArg1, void* pArg2)
{
    Object_14019C9C0* pObject = reinterpret_cast<Object_14019C9C0*>(
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Alloc(0x198, 4));
    if (pObject)
    {
        Object_1405FEA10(pObject, pArg1, pArg2);
        pObject->n168 = 0;
        pObject->pVtbl = g_0000000141634358;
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
