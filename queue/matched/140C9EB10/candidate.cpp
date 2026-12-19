#include <windows.h>

struct Node_140C9EBB0
{
    char pad00[0x20];
    unsigned int nFlags;                    // 0x20, bit 1: held, not to be taken
    char pad24[0x28 - 0x24];
    unsigned long long nQueuedTick;         // 0x28
    Node_140C9EBB0* pNext;                  // 0x30
    Node_140C9EBB0* pPrev;                  // 0x38
};

extern Node_140C9EBB0* g_0000000141EAADB0;   // 0x0000000141EAADB0
extern Node_140C9EBB0* g_0000000141EAADB8;   // 0x0000000141EAADB8
extern Node_140C9EBB0* g_0000000141EAADC0;   // 0x0000000141EAADC0
extern Node_140C9EBB0* g_0000000141EAADC8;   // 0x0000000141EAADC8

// Appends a node to the tail of one of two global lists (head and tail pairs at 0x141EAADB0 and
// 0x141EAADC0) and stamps it with the current tick count.
// 0x0000000140C9EB10
void sub_0000000140C9EB10(void* pUnused, Node_140C9EBB0* pNode, int bSecond)
{
    if (bSecond)
    {
        if (!g_0000000141EAADC8)
        {
            g_0000000141EAADC0 = pNode;
            g_0000000141EAADC8 = pNode;
        }
        else
        {
            g_0000000141EAADC8->pNext = pNode;
            pNode->pPrev = g_0000000141EAADC8;
            g_0000000141EAADC8 = pNode;
        }
    }
    else
    {
        if (!g_0000000141EAADB8)
            g_0000000141EAADB0 = pNode;
        else
        {
            g_0000000141EAADB8->pNext = pNode;
            pNode->pPrev = g_0000000141EAADB8;
        }
        g_0000000141EAADB8 = pNode;
    }
    pNode->nQueuedTick = GetTickCount64();
}
