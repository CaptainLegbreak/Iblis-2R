struct Element_141278E00
{
    char data[0x10];
};

struct Repeated_141278E00
{
    Element_141278E00* pData;
    unsigned long long nSize;
};

void sub_0000000140A7D770(Element_141278E00* pElement);   // 0x0000000140A7D770

struct Message_141278E00
{
    const void* pVtbl;
    Repeated_141278E00* pItems;                    // 0x08
    volatile int nCachedSize;               // 0x10: written like an atomic, in place
    int nUnk14;
    unsigned long long nUnk18;              // 0x18
    unsigned long long nUnk20;              // 0x20
    unsigned long long nUnk28;              // 0x28
};

// Clears the message: resets its fields, clears every repeated element and empties the list.
// 0x0000000141278E00
void sub_0000000141278E00(Message_141278E00* pThis)
{
    *reinterpret_cast<int*>(&pThis->nUnk18) = 0;
    pThis->nCachedSize = 0;
    Repeated_141278E00* pItems = pThis->pItems;
    if (pItems)
    {
        for (int i = 0; i < pItems->nSize; ++i)
        {
            sub_0000000140A7D770(&pItems->pData[i]);
            pItems = pThis->pItems;
        }
        pItems->nSize = 0;
    }
}
