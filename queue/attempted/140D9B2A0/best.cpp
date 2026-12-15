struct Child_140D9B2A0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual int Apply(int nValue) = 0;    // slot 28 (0xE0)
    char pad08[0x4C - 0x08];
    unsigned int nFlags;     // 0x4C
};

struct Owner_140D9B2A0
{
    char pad00[0x88];
    int nCount;                         // 0x88
    char pad8C[4];
    Child_140D9B2A0* pChildren[0x10];   // 0x90
    char padTail[0x114 - 0x110];
    unsigned int nFlags;                // 0x114
};

// Passes nValue to each child's slot 28 and returns the first non-zero result after calling every child; no first
// child returns 0x24, a value below -1 returns 0x25.
// 0x0000000140D9B2A0
int sub_0000000140D9B2A0(Owner_140D9B2A0* pOwner, int nValue)
{
    int nResult = 0;
    Child_140D9B2A0** ppChild = pOwner->pChildren;
    if (!*ppChild)
    {
        nResult = 0x24;
    }
    else if (nValue < -1)
    {
        nResult = 0x25;
    }
    else
    {
        for (int i = 0; i < pOwner->nCount; ++i, ++ppChild)
        {
            int nChildResult = (*ppChild)->Apply(nValue);
            if (!nResult)
            {
                nResult = nChildResult;
            }
        }
    }
    return nResult;
}
