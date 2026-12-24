#include <new>

class Allocator_140C476D0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416A8800[];   // 0x00000001416A8800

struct Object_140C476D0
{
    const void* pVtbl;                      // 0x000
    char pad008[0xBD0 - 0x008];
    unsigned short nState;                  // 0xBD0
    char padBD2[0xBD8 - 0xBD2];
};

struct sub_0000000140649500_Object;
struct Object_140649500
{
    Object_140649500(void* pArg1, void* pArg2);   // 0x0000000140649500
};

// Allocates a 0xBD8-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and clears 0xBD0.
// 0x0000000140C476D0
Object_140C476D0* sub_0000000140C476D0(void* pUnused, void* pFirst, void* pSecond)
{
    Object_140C476D0* pObject = (Object_140C476D0*)reinterpret_cast<Allocator_140C476D0*>((char*)&g_0000000141998D18)->Alloc(0xBD8, 4);
    if (pObject)
    {
        ((sub_0000000140649500_Object*)new (pObject) Object_140649500(pFirst, pSecond));
        pObject->pVtbl = g_00000001416A8800;
        pObject->nState = 0;
        return pObject;
    }
    return 0;
}
