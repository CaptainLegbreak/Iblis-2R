class Allocator_0000000140646F80
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416538A0[];   // 0x00000001416538A0

void* Base_140649500(void* pThis, void* pArg1, void* pArg2);   // 0x00000001405FD100

struct Object_0000000140646F80
{
    const void* pVtbl;
    char pad8[0xA80];
    long long nA88;
};

// Allocates a 0xA90-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and sets the field at 0xA88 to 200.
// 0x0000000140646F80
Object_0000000140646F80* sub_0000000140646F80(void* pUnused, void* pArg1, void* pArg2)
{
    Object_0000000140646F80* pObject = static_cast<Object_0000000140646F80*>(reinterpret_cast<Allocator_0000000140646F80*>((char*)&g_0000000141998D18)->Alloc(0xA90, 4));
    if (pObject)
    {
        Base_140649500(pObject, pArg1, pArg2);
        pObject->pVtbl = g_00000001416538A0;
        pObject->nA88 = 200;
        return pObject;
    }
    return nullptr;
}
