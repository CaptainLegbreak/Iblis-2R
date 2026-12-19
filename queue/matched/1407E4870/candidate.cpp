#include "D2R/Allocator.h"
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_00000001417557E0[];   // 0x00000001417557E0

struct Object_1407E4870
{
    const void* pVtbl;              // 0x00
    char unk0x08[8];
    int nMode;                      // 0x10, negative: the block below is owned
    char unk0x14[0xC];
    void* pBlock;                   // 0x20
};

// Scalar deleting destructor: frees the owned block through the free hook, then frees the object when bit 0 is set.
// 0x00000001407E4870
Object_1407E4870* sub_00000001407E4870(Object_1407E4870* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417557E0;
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
