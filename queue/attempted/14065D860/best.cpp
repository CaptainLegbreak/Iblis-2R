class Allocator_14065D860
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

void* sub_000000014066E350(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066E350
extern const char g_000000014173DA60[];   // 0x000000014173DA60

struct Object_14065D860
{
    const void* pVtbl;                      // 0x000
    unsigned char aBase008[0x168 - 0x8];
    int n168;                               // 0x168
    int n16C;                               // 0x16C
    int nFlags170;                          // 0x170
};

// Allocates a 0x178-byte object (4-byte aligned), constructs its base, then sets its own vtable and fields.
// 0x000000014065D860
Object_14065D860* sub_000000014065D860(void* pUnused, void* pArg1, void* pArg2)
{
    Object_14065D860* pObject = static_cast<Object_14065D860*>(reinterpret_cast<Allocator_14065D860*>(g_0000000141A87F18)->Alloc(0x178, 4));
    if (pObject)
    {
        sub_000000014066E350(pObject, pArg1, pArg2);
        pObject->pVtbl = g_000000014173DA60;
        pObject->nFlags170 = 0x40000000;
        pObject->n168 = 0;
        pObject->n16C = 0;
        return pObject;
    }
    return nullptr;
}
