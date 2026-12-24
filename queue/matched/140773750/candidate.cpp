#include "D2R/Allocator.h"
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_00000001416686B0[];   // 0x00000001416686B0

struct Object_140773750
{
    const void* pVtbl;              // 0x00
    char unk0x08[8];
    int nMode;                      // 0x10, negative: the block below is owned
    char unk0x14[0xC];
    void* pBlock;                   // 0x20
};

// Scalar deleting destructor: frees the owned block through the free hook, then frees the object when bit 0 is set.
// 0x0000000140773750
Object_140773750* sub_0000000140773750(Object_140773750* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416686B0;
    if (pThis->nMode < 0)
    {
        void* pBlock = pThis->pBlock;
        if (pBlock)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pBlock, 0);
            else
                sub_0000000140771F10(pBlock, 0);
        }
        pThis->pBlock = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
