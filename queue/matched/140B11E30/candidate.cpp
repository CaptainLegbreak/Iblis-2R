typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Node_140B11E30 { void* pData; Node_140B11E30* pNext; };
struct Owner_140B11E30
{
    char pad[0x1348];
    int nBuckets;
    int pad134C;
    Node_140B11E30** ppBuckets;
};

// 0x0000000140B11E30
void sub_0000000140B11E30(Owner_140B11E30* self)
{
    if (self->nBuckets)
    {
        for (int i = 0; i < self->nBuckets; ++i)
        {
            Node_140B11E30* node = self->ppBuckets[i];
            while (node)
            {
                Node_140B11E30* next = node->pNext;
                gpfn_00000001418A86E8(node->pData);
                node->pData = nullptr;
                gpfn_00000001418A86E8(node);
                node = next;
            }
            self->ppBuckets[i] = nullptr;
        }
        gpfn_00000001418A86E8(self->ppBuckets);
        self->ppBuckets = nullptr;
        self->nBuckets = 0;
    }
}
