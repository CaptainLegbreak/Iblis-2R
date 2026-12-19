struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node {
    Node* next;   // 0x00
};

extern unsigned long long g_00000001419EB808;   // 0x00000001419EB808
extern Node** g_00000001419EB810;   // 0x00000001419EB810
extern unsigned long long g_00000001419EB818;   // 0x00000001419EB818

// Empties a global hash table: frees every node, clears each bucket and resets the count.
// 0x000000014019B2F0
void sub_000000014019B2F0()
{
    if (g_00000001419EB810)
    {
        for (unsigned long long i = 0; i < g_00000001419EB808; ++i)
        {
            Node* pNode = g_00000001419EB810[i];
            while (pNode)
            {
                Node* pNext = pNode->next;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            g_00000001419EB810[i] = nullptr;
        }
    }
    g_00000001419EB818 = 0;
}
