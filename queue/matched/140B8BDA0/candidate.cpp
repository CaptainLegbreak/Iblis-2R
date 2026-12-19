typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Node_140B8BDA0 { void* pData; Node_140B8BDA0* pNext; };
struct Owner_140B8BDA0
{
    char pad[0x1348];
    int nBuckets;
    int pad134C;
    Node_140B8BDA0** ppBuckets;
};

// 0x0000000140B8BDA0
void sub_0000000140B8BDA0(Owner_140B8BDA0* self)
{
    if (self->nBuckets)
    {
        for (int i = 0; i < self->nBuckets; ++i)
        {
            Node_140B8BDA0* node = self->ppBuckets[i];
            while (node)
            {
                Node_140B8BDA0* next = node->pNext;
                gpfn_0000000141997548(node->pData);
                node->pData = nullptr;
                gpfn_0000000141997548(node);
                node = next;
            }
            self->ppBuckets[i] = nullptr;
        }
        gpfn_0000000141997548(self->ppBuckets);
        self->ppBuckets = nullptr;
        self->nBuckets = 0;
    }
}
