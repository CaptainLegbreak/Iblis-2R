typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Node_140B0B0D0
{
    Node_140B0B0D0* pNext;      // 0x00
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
// free callback in the global pointer at 0x1418A86E8.
// 0x0000000140B0B0D0
void sub_0000000140B0B0D0(Node_140B0B0D0* pNode)
{
    while (pNode)
    {
        Node_140B0B0D0* pNext = pNode->pNext;
        gpfn_00000001418A86E8(pNode->p38);
        gpfn_00000001418A86E8(pNode->p28);
        gpfn_00000001418A86E8(pNode->p18);
        gpfn_00000001418A86E8(pNode->p20);
        gpfn_00000001418A86E8(pNode->p08);
        gpfn_00000001418A86E8(pNode->p10);
        gpfn_00000001418A86E8(pNode->p48);
        gpfn_00000001418A86E8(pNode->p40);
        gpfn_00000001418A86E8(pNode);
        pNode = pNext;
    }
}
