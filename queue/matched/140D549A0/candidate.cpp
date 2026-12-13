struct sub_0000000140D549A0_Handler
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Unk20() = 0;
    virtual void Unk28() = 0;
    virtual void Unk30() = 0;
    virtual void Unk38() = 0;
    virtual void Unk40() = 0;
    virtual void Unk48(int nValue) = 0;    // 0x48
    virtual void Unk50(int nValue) = 0;    // 0x50
};

struct sub_0000000140D549A0_Object
{
    unsigned char aUnk000[0x170];
    sub_0000000140D549A0_Handler* pFirst;   // 0x170
    sub_0000000140D549A0_Handler* pSecond;  // 0x178
    unsigned char aUnk180[0x318];
    void* pUnk498;                          // 0x498
};

// 0x0000000140D549A0
void sub_0000000140D549A0(sub_0000000140D549A0_Object* pThis)
{
    if (pThis->pFirst)
    {
        pThis->pFirst->Unk48(0);
        pThis->pFirst->Unk50(0);
    }
    if (pThis->pSecond)
    {
        pThis->pSecond->Unk48(0);
        pThis->pSecond->Unk50(0);
    }
    pThis->pUnk498 = nullptr;
}
