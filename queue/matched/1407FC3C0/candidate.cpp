#include "D2R/Allocator.h"
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_0000000141756748[];   // 0x0000000141756748

struct Object_1407FC3C0
{
    const void* pVtbl;              // 0x00
    char unk0x08[8];
    int nMode;                      // 0x10, negative: the block below is owned
    char unk0x14[4];
    void* pBlock;                   // 0x18
};

// Scalar deleting destructor: frees the owned block through the free hook, then frees the object when bit 0 is set.
// 0x00000001407FC3C0
Object_1407FC3C0* sub_00000001407FC3C0(Object_1407FC3C0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141756748;
    if (pThis->nMode < 0)
    {
        void* pBlock = pThis->pBlock;
        if (pBlock)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pBlock, 0);
            else
                sub_00000001407E3030(pBlock, 0);
        }
        pThis->pBlock = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
