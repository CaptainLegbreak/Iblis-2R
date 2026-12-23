#include <new>

class Allocator_140CC27B0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141795B78[];   // 0x0000000141795B78

struct Object_140CC27B0
{
    const void* pVtbl;                      // 0x000
    char pad008[0xBD0 - 0x008];
    unsigned short nState;                  // 0xBD0
    char padBD2[0xBD8 - 0xBD2];
};

struct sub_00000001406B8CB0_Object;
struct Object_1406B8CB0
{
    Object_1406B8CB0(void* pArg1, void* pArg2);   // 0x00000001406B8CB0
};

// Allocates a 0xBD8-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and clears 0xBD0.
// 0x0000000140CC27B0
Object_140CC27B0* sub_0000000140CC27B0(void* pUnused, void* pFirst, void* pSecond)
{
    Object_140CC27B0* pObject = (Object_140CC27B0*)reinterpret_cast<Allocator_140CC27B0*>((char*)&g_0000000141A87F18)->Alloc(0xBD8, 4);
    if (pObject)
    {
        ((sub_00000001406B8CB0_Object*)new (pObject) Object_1406B8CB0(pFirst, pSecond));
        pObject->pVtbl = g_0000000141795B78;
        pObject->nState = 0;
        return pObject;
    }
    return 0;
}
