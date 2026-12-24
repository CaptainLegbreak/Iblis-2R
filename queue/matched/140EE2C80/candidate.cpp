// Builds the object in place: two base steps, its own vtable, and two cleared pointers.
#include <new>

extern void* g_00000001416C3770[];   // 0x00000001416C3770

struct sub_0000000140EE2C80_Object
{
    void** pVtbl;        // +0x00
    char unk0x08[0x68];
    void* pFirst;        // +0x70
    void* pSecond;       // +0x78
};

void sub_0000000140EE28A0(char* pObject);   // 0x0000000140EE28A0
struct Object_140EE1820
{
    Object_140EE1820();   // 0x0000000140EE1820
};

// 0x0000000140EE2C80
sub_0000000140EE2C80_Object* sub_0000000140EE2C80(sub_0000000140EE2C80_Object* pThis)
{
    if (pThis)
    {
        sub_0000000140EE28A0((char*)pThis);
        new (pThis) Object_140EE1820();
        pThis->pVtbl = g_00000001416C3770;
        pThis->pFirst = nullptr;
        pThis->pSecond = nullptr;
        return pThis;
    }
    return nullptr;
}
