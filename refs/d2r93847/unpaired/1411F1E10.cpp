// Frees a singly linked list (next at +0x28) through the free hook 0x1428867E8. Written from the disassembly.

typedef void (*sub_00000001411D3590_FreeFunc)(void* pMemory);

struct sub_00000001411F1E10_Node
{
    char _unk0x00[0x28];
    sub_00000001411F1E10_Node* pNext;                // +0x28
};

extern sub_00000001411D3590_FreeFunc g_00000001428867E8;   // 0x00000001428867E8

// 0x00000001411F1E10
void sub_00000001411F1E10(sub_00000001411F1E10_Node* pNode)
{
    while (pNode)
    {
        sub_00000001411F1E10_Node* pNext = pNode->pNext;
        g_00000001428867E8(pNode);
        pNode = pNext;
    }
}
