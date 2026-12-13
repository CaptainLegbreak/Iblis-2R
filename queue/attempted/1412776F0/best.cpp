struct Element_1412776F0
{
    char data[0x10];
};

struct Repeated_1412776F0
{
    Element_1412776F0* pData;
    unsigned long long nSize;
};

void sub_0000000140A7D770(Element_1412776F0* pElement);   // 0x0000000140A7D770

struct Message_1412776F0
{
    const void* pVtbl;
    Repeated_1412776F0* pItems;                    // 0x08
    volatile int nCachedSize;               // 0x10: written like an atomic, in place
    int nUnk14;
    unsigned long long nUnk18;              // 0x18
    unsigned long long nUnk20;              // 0x20
    unsigned long long nUnk28;              // 0x28
};

// Clears the message: resets its fields, clears every repeated element and empties the list.
// 0x00000001412776F0
void sub_00000001412776F0(Message_1412776F0* pThis)
{
    *reinterpret_cast<int*>(&pThis->nUnk20) = 0;
    pThis->nCachedSize = 0;
    Repeated_1412776F0* pItems = pThis->pItems;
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
