struct IContext_140887A70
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
    virtual void Bind_B0(int nStage, void* pData, unsigned int nCount, unsigned int nStride);   // 0xB0
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Bind_248(int nStage, void* pData, unsigned int nCount, unsigned int nStride);   // 0x248
};

struct Device_140887A70
{
    void* pVtbl;                            // 0x00
    char unk0x08[0x18];
    IContext_140887A70 tContext;            // 0x20
};

struct Renderer_140887A70
{
    Device_140887A70* pUnknown00;           // 0x00
    Device_140887A70* pDevice;              // 0x08
};

struct Batch_140887A70
{
    char unk0x0000[0xF340];
    void* pData;                            // 0xF340
    char unk0xF348[0x08];
    unsigned int nCount;                    // 0xF350
};

// Binds the batch's 0x5A0-byte records to stages 1 and 9 through one entry point and to stage 0 through another.
// 0x0000000140887A70
void sub_0000000140887A70(Batch_140887A70* pBatch, Renderer_140887A70* pRenderer)
{
    pRenderer->pDevice->tContext.Bind_248(1, pBatch->pData, pBatch->nCount, 0x5A0);
    pRenderer->pDevice->tContext.Bind_248(9, pBatch->pData, pBatch->nCount, 0x5A0);
    pRenderer->pDevice->tContext.Bind_B0(0, pBatch->pData, pBatch->nCount, 0x5A0);
}
