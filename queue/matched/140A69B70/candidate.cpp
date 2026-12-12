struct Unk140A69B70;

struct Unk140A69B70HandlerVtbl
{
    void* apSlots[3];
    void (* volatile pfnHandle)(void* pThis, Unk140A69B70* pOwner);   // +0x18 (volatile keeps the slot load in a register before the call)
};

struct Unk140A69B70Handler
{
    Unk140A69B70HandlerVtbl* pVtbl;
};

struct Unk140A69B70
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
    virtual Unk140A69B70Handler* GetHandler();   // +0x88
};

// 0x0000000140A69B70
void sub_0000000140A69B70(Unk140A69B70* pThis)
{
    Unk140A69B70Handler* pHandler = pThis->GetHandler();
    auto pfnHandle = pHandler->pVtbl->pfnHandle;
    pfnHandle(pHandler, pThis);
}
