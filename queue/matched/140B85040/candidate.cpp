typedef void (*FreeFn_140B85040)(void* pMemory);
extern FreeFn_140B85040 gpfn_0000000141997548;   // 0x0000000141997548

struct Node_140B85040
{
    Node_140B85040* pNext;      // 0x00
    void* p08;                  // 0x08
    void* p10;                  // 0x10
    void* p18;                  // 0x18
    void* p20;                  // 0x20
    void* p28;                  // 0x28
    void* p30;                  // 0x30
    void* p38;                  // 0x38
    void* p40;                  // 0x40
    void* p48;                  // 0x48
};

// Frees every node of the list, with the eight blocks each node owns, through the
// free callback in the global pointer at 0x141997548.
// 0x0000000140B85040
void sub_0000000140B85040(Node_140B85040* pNode)
{
    while (pNode)
    {
        Node_140B85040* pNext = pNode->pNext;
        gpfn_0000000141997548(pNode->p38);
        gpfn_0000000141997548(pNode->p28);
        gpfn_0000000141997548(pNode->p18);
        gpfn_0000000141997548(pNode->p20);
        gpfn_0000000141997548(pNode->p08);
        gpfn_0000000141997548(pNode->p10);
        gpfn_0000000141997548(pNode->p48);
        gpfn_0000000141997548(pNode->p40);
        gpfn_0000000141997548(pNode);
        pNode = pNext;
    }
}
