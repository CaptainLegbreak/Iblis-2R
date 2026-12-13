struct Element_14107BE80
{
    int aValues[3];                         // 0x00

    Element_14107BE80();   // 0x00000001403264A0
};

struct Source_14107BE80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void GetPair(Element_14107BE80* pPair);   // vtable +0x18
    unsigned char pad08[0x1C - 0x8];
    int n1C;                                // 0x1C
};

void sub_0000000140F060C0(void* pTarget, Element_14107BE80* pPair, int* pValue);   // 0x0000000140F060C0

// Reads a pair of elements from the source and passes them, with the source's value at +0x1C, to the target.
// 0x000000014107BE80
void sub_000000014107BE80(Source_14107BE80* pThis, void* pTarget)
{
    Element_14107BE80 aPair[2];
    pThis->GetPair(aPair);
    sub_0000000140F060C0(pTarget, aPair, &pThis->n1C);
}
