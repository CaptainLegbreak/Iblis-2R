struct sub_0000000141078A40_Item
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
};

struct sub_0000000141078A40_Owner
{
    char pad0x00[0x20];
    void* pTarget;                              // 0x20
    sub_0000000141078A40_Item* pFirst;          // 0x28
    sub_0000000141078A40_Item* pSecond;         // 0x30
};

// 0x0000000141078DE0
void sub_0000000141078DE0(void* pTarget);

// 0x0000000141078A40
void sub_0000000141078A40(sub_0000000141078A40_Owner* pThis)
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
        sub_0000000141078DE0(pThis->pTarget);
    }
}
