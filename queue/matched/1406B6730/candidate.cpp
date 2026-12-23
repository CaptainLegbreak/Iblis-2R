class Allocator_00000001406B6730
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141740528[];   // 0x0000000141740528

void* Base_1406B8CB0(void* pThis, void* pArg1, void* pArg2);   // 0x000000014066CA40

struct Object_00000001406B6730
{
    const void* pVtbl;
    char pad8[0xA80];
    long long nA88;
};

// Allocates a 0xA90-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and sets the field at 0xA88 to 200.
// 0x00000001406B6730
Object_00000001406B6730* sub_00000001406B6730(void* pUnused, void* pArg1, void* pArg2)
{
    Object_00000001406B6730* pObject = static_cast<Object_00000001406B6730*>(reinterpret_cast<Allocator_00000001406B6730*>((char*)&g_0000000141A87F18)->Alloc(0xA90, 4));
    if (pObject)
    {
        Base_1406B8CB0(pObject, pArg1, pArg2);
        pObject->pVtbl = g_0000000141740528;
        pObject->nA88 = 200;
        return pObject;
    }
    return nullptr;
}
