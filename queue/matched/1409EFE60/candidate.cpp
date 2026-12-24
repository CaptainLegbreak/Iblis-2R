struct Unk1409EFE60;

struct Unk1409EFE60HandlerVtbl
{
    void* apSlots[3];
    void (* volatile pfnHandle)(void* pThis, Unk1409EFE60* pOwner);   // +0x18 (volatile keeps the slot load in a register before the call)
};

struct Unk1409EFE60Handler
{
    Unk1409EFE60HandlerVtbl* pVtbl;
};

struct Unk1409EFE60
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
    virtual Unk1409EFE60Handler* GetHandler();   // +0x88
};

// 0x00000001409EFE60
void sub_00000001409EFE60(Unk1409EFE60* pThis)
{
    Unk1409EFE60Handler* pHandler = pThis->GetHandler();
    auto pfnHandle = pHandler->pVtbl->pfnHandle;
    pfnHandle(pHandler, pThis);
}
