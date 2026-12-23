class Allocator_0000000140D12830
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179C490[];   // 0x000000014179C490

void* Object_14066E350(void* pThis, void* pArg1, void* pArg2);   // 0x000000014066E350

struct Object_0000000140D12830
{
    const void* pVtbl;
    char pad8[0x160];
    struct { void* pFirst; void* pLast; } tList;
};

// Allocates a 0x180-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and clears a two-pointer list.
// 0x0000000140D12830
Object_0000000140D12830* sub_0000000140D12830(void* pUnused, void* pArg1, void* pArg2)
{
    Object_0000000140D12830* pObject = static_cast<Object_0000000140D12830*>(reinterpret_cast<Allocator_0000000140D12830*>((char*)&g_0000000141A87F18)->Alloc(0x180, 4));
    if (pObject)
    {
        Object_14066E350(pObject, pArg1, pArg2);
        pObject->pVtbl = g_000000014179C490;
        pObject->tList = {};
        return pObject;
    }
    return nullptr;
}
