struct sub_0000000140FF4770_Item
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
};

struct sub_0000000140FF4770_Owner
{
    char pad0x00[0x20];
    void* pTarget;                              // 0x20
    sub_0000000140FF4770_Item* pFirst;          // 0x28
    sub_0000000140FF4770_Item* pSecond;         // 0x30
};

// 0x0000000140FF4B10
void sub_0000000140FF4B10(void* pTarget);

// 0x0000000140FF4770
void sub_0000000140FF4770(sub_0000000140FF4770_Owner* pThis)
{
    if (pThis->pFirst != nullptr)
    {
        pThis->pFirst->Unk30();
    }
    if (pThis->pSecond != nullptr)
    {
        pThis->pSecond->Unk30();
    }
    if (pThis->pTarget != nullptr)
    {
        sub_0000000140FF4B10(pThis->pTarget);
    }
}
