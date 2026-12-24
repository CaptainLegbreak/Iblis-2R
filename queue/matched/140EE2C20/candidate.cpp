// Allocates the object (0x80 bytes, through the allocator hook when one is set) and builds it in place:
// sub_0000000140EE2C80's body, inlined here at link time.
#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
extern void* g_00000001416C3770[];   // 0x00000001416C3770

struct sub_0000000140EE2C80_Object
{
    void** pVtbl;        // +0x00
    char unk0x08[0x68];
    void* pFirst;        // +0x70
    void* pSecond;       // +0x78
};

void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50
void sub_0000000140EE28A0(char* pObject);   // 0x0000000140EE28A0
struct Object_140EE1820
{
    Object_140EE1820();   // 0x0000000140EE1820
};

// 0x0000000140EE2C20
sub_0000000140EE2C80_Object* sub_0000000140EE2C20()
{
    sub_0000000140EE2C80_Object* pThis;
    if (g_0000000141CF8060)
        pThis = (sub_0000000140EE2C80_Object*)g_0000000141CF8060(0x80, 8, 0);
    else
        pThis = (sub_0000000140EE2C80_Object*)sub_0000000140771E50(0x80, 8, 0);
    if (pThis)
    {
        sub_0000000140EE28A0((char*)pThis);
        ((void*)new (pThis) Object_140EE1820());
        pThis->pVtbl = g_00000001416C3770;
        pThis->pFirst = nullptr;
        pThis->pSecond = nullptr;
        return pThis;
    }
    return nullptr;
}
