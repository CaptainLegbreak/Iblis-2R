// Frees a chain of nodes and, recursively, each node's child chain, skipping the strings the flags mark as borrowed.
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Node_140BB05E0
{
    Node_140BB05E0* pNext;                  // 0x00
    void* p08;                              // 0x08
    unsigned char pad10[0x18 - 0x10];
    void* p18;                              // 0x18
    unsigned char pad20[0x38 - 0x20];
    void* p38;                              // 0x38
    unsigned char pad40[0x48 - 0x40];
    Node_140BB05E0* pChild;                 // 0x48
    unsigned int nFlags;                    // 0x50
    unsigned char pad54[0x58 - 0x54];
    void* p58;                              // 0x58
};

// 0x0000000140BB05E0
void sub_0000000140BB05E0(Node_140BB05E0* pNode)
{
    while (pNode)
    {
        Node_140BB05E0* pNext = pNode->pNext;
        sub_0000000140BB05E0(pNode->pChild);
        if (!(pNode->nFlags & 4))
            gpfn_0000000141997548(pNode->p08);
        if (!(pNode->nFlags & 0x58))
            gpfn_0000000141997548(pNode->p18);
        gpfn_0000000141997548(pNode->p38);
        gpfn_0000000141997548(pNode->p58);
        gpfn_0000000141997548(pNode);
        pNode = pNext;
    }
}
