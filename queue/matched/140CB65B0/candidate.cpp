class Allocator_0000000140C8FDD0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416B0BD0[];   // 0x00000001416B0BD0

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

struct Object_140CB65B0
{
    const void* pVtbl;
    char pad8[0x168 - 0x8];
    int nCount;                             // 0x168
    void* pFirst;                           // 0x170
    void* pLast;                            // 0x178
    int nState;                             // 0x180
};

// Allocates a 0x188-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and clears its fields.
// 0x0000000140CB65B0
Object_140CB65B0* sub_0000000140CB65B0(void* pUnused, void* pArg1, void* pArg2)
{
    Object_140CB65B0* pObject = static_cast<Object_140CB65B0*>(reinterpret_cast<Allocator_0000000140C8FDD0*>((char*)&g_0000000141998D18)->Alloc(0x188, 4));
    if (pObject)
    {
        Object_1405FEA10(pObject, pArg1, pArg2);
        pObject->pVtbl = g_00000001416B0BD0;
        pObject->nCount = 0;
        pObject->pFirst = 0;
        pObject->pLast = 0;
        pObject->nState = 0;
        return pObject;
    }
    return nullptr;
}
