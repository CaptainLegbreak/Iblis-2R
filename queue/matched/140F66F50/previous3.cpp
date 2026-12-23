// Allocates the object (0x80 bytes, through the allocator hook when one is set) and builds it in place:
// sub_0000000140F66FB0's body, inlined here at link time.
#include <new>

typedef void* (*AllocHook_140F66F50)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_140F66F50 g_0000000141DE7268; // 0x0000000141DE7268
extern void* g_00000001417B0D70[];   // 0x00000001417B0D70

struct sub_0000000140F66FB0_Object
{
    void** pVtbl;        // +0x00
    char unk0x08[0x68];
    void* pFirst;        // +0x70
    void* pSecond;       // +0x78
};

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70
void sub_0000000140F66BD0(char* pObject);   // 0x0000000140F66BD0
struct Object_140F65B50
{
    Object_140F65B50();   // 0x0000000140F65B50
};

// 0x0000000140F66F50
sub_0000000140F66FB0_Object* sub_0000000140F66F50()
{
    sub_0000000140F66FB0_Object* pThis;
    if (g_0000000141DE7268)
        pThis = (sub_0000000140F66FB0_Object*)g_0000000141DE7268(0x80, 8, 0);
    else
        pThis = (sub_0000000140F66FB0_Object*)sub_00000001407E2F70(0x80, 8, 0);
    if (pThis)
    {
        sub_0000000140F66BD0((char*)pThis);
        ((void*)new (pThis) Object_140F65B50());
        pThis->pVtbl = g_00000001417B0D70;
        pThis->pFirst = nullptr;
        pThis->pSecond = nullptr;
        return pThis;
    }
    return nullptr;
}
