struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node {
    Node* next;   // 0x00
};

extern unsigned long long g_00000001418FC798;   // 0x00000001418FC798
extern Node** g_00000001418FC7A0;   // 0x00000001418FC7A0
extern unsigned long long g_00000001418FC7A8;   // 0x00000001418FC7A8

// Empties a global hash table: frees every node, clears each bucket and resets the count.
// 0x0000000140160010
void sub_0000000140160010()
{
    if (g_00000001418FC7A0)
    {
        for (unsigned long long i = 0; i < g_00000001418FC798; ++i)
        {
            Node* pNode = g_00000001418FC7A0[i];
            while (pNode)
            {
                Node* pNext = pNode->next;
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
            g_00000001418FC7A0[i] = nullptr;
        }
    }
    g_00000001418FC7A8 = 0;
}
