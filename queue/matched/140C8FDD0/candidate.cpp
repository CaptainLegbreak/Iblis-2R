class Allocator_0000000140C8FDD0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AEED8[];   // 0x00000001416AEED8

void* Object_1405FEA10(void* pThis, void* pArg1, void* pArg2);   // 0x00000001405FEA10

struct Object_0000000140C8FDD0
{
    const void* pVtbl;
    char pad8[0x160];
    struct { void* pFirst; void* pLast; } tList;
};

// Allocates a 0x180-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and clears a two-pointer list.
// 0x0000000140C8FDD0
Object_0000000140C8FDD0* sub_0000000140C8FDD0(void* pUnused, void* pArg1, void* pArg2)
{
    Object_0000000140C8FDD0* pObject = static_cast<Object_0000000140C8FDD0*>(reinterpret_cast<Allocator_0000000140C8FDD0*>((char*)&g_0000000141998D18)->Alloc(0x180, 4));
    if (pObject)
    {
        Object_1405FEA10(pObject, pArg1, pArg2);
        pObject->pVtbl = g_00000001416AEED8;
        pObject->tList = {};
        return pObject;
    }
    return nullptr;
}
