struct Element_140FF7BB0
{
    int aValues[3];                         // 0x00

    Element_140FF7BB0();   // 0x00000001402DCFB0
};

struct Source_140FF7BB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void GetPair(Element_140FF7BB0* pPair);   // vtable +0x18
    unsigned char pad08[0x1C - 0x8];
    int n1C;                                // 0x1C
};

void sub_0000000140E81D90(void* pTarget, Element_140FF7BB0* pPair, int* pValue);   // 0x0000000140E81D90

// Reads a pair of elements from the source and passes them, with the source's value at +0x1C, to the target.
// 0x0000000140FF7BB0
void sub_0000000140FF7BB0(Source_140FF7BB0* pThis, void* pTarget)
{
    Element_140FF7BB0 aPair[2];
    pThis->GetPair(aPair);
    sub_0000000140E81D90(pTarget, aPair, &pThis->n1C);
}
