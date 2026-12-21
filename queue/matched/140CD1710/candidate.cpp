struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};

extern char g_0000000141A87F18[];               // 0x0000000141A87F18
extern const char g_00000001417973C8[];         // 0x00000001417973C8

void* sub_000000014066CA40(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066CA40

struct Object_140CD1710
{
    const void* pVtbl;                          // 0x00
    char aBase[0xA80];                          // 0x08
    int nA88;                                   // 0xA88
    int nA8C;                                   // 0xA8C
    int nA90;                                   // 0xA90
    int nA94;                                   // 0xA94
    int nA98;                                   // 0xA98
    int nA9C;                                   // 0xA9C
};

// Allocates and constructs a 0xAA0-byte object from the shared allocator. Returns null on failure.
// 0x0000000140CD1710
Object_140CD1710* sub_0000000140CD1710(void* pUnused, void* pArg1, void* pArg2)
{
    Object_140CD1710* pObject = reinterpret_cast<Object_140CD1710*>(
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Alloc(0xAA0, 4));
    if (pObject)
    {
        sub_000000014066CA40(pObject, pArg1, pArg2);
        pObject->nA88 = 0;
        pObject->pVtbl = g_00000001417973C8;
        pObject->nA8C = 1;
        pObject->nA90 = -1;
        pObject->nA94 = 2;
        pObject->nA98 = 3;
        pObject->nA9C = -1;
        return pObject;
    }
    return nullptr;
}
