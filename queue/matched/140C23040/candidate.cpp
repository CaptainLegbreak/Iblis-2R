#include <windows.h>

struct Node_140C230E0
{
    char pad00[0x20];
    unsigned int nFlags;                    // 0x20, bit 1: held, not to be taken
    char pad24[0x28 - 0x24];
    unsigned long long nQueuedTick;         // 0x28
    Node_140C230E0* pNext;                  // 0x30
    Node_140C230E0* pPrev;                  // 0x38
};

extern Node_140C230E0* g_0000000141DBB9F0;   // 0x0000000141DBB9F0
extern Node_140C230E0* g_0000000141DBB9F8;   // 0x0000000141DBB9F8
extern Node_140C230E0* g_0000000141DBBA00;   // 0x0000000141DBBA00
extern Node_140C230E0* g_0000000141DBBA08;   // 0x0000000141DBBA08

// Appends a node to the tail of one of two global lists (head and tail pairs at 0x141DBB9F0 and
// 0x141DBBA00) and stamps it with the current tick count.
// 0x0000000140C23040
void sub_0000000140C23040(void* pUnused, Node_140C230E0* pNode, int bSecond)
{
    if (bSecond)
    {
        if (!g_0000000141DBBA08)
        {
            g_0000000141DBBA00 = pNode;
            g_0000000141DBBA08 = pNode;
        }
        else
        {
            g_0000000141DBBA08->pNext = pNode;
            pNode->pPrev = g_0000000141DBBA08;
            g_0000000141DBBA08 = pNode;
        }
    }
    else
    {
        if (!g_0000000141DBB9F8)
            g_0000000141DBB9F0 = pNode;
        else
        {
            g_0000000141DBB9F8->pNext = pNode;
            pNode->pPrev = g_0000000141DBB9F8;
        }
        g_0000000141DBB9F8 = pNode;
    }
    pNode->nQueuedTick = GetTickCount64();
}
