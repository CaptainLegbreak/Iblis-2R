struct sub_00000001409997F0_Range
{
    void* pBegin;
    void* pEnd;
};

struct sub_00000001409997F0_Device
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Submit(void* pSource, void* p2, void* p3, int nKind, sub_00000001409997F0_Range* pRange);
};

struct sub_00000001409997F0_Buffer
{
    char pad0x00[0x10];
    void* pData;                                    // 0x10
};

struct sub_00000001409997F0_Context
{
    char pad0x00[0x10];
    sub_00000001409997F0_Device* pDevice;           // 0x10
};

struct sub_00000001409997F0_Pass
{
    char pad0x00[0x20];
    void* pSource;                                  // 0x20
    void* pUnk28;                                   // 0x28
    sub_00000001409997F0_Buffer* pFirst;            // 0x30
    void* pUnk38;                                   // 0x38
    sub_00000001409997F0_Buffer* pSecond;           // 0x40
};

// 0x00000001409997F0
void sub_00000001409997F0(sub_00000001409997F0_Pass* pPass, sub_00000001409997F0_Context* pContext)
{
    sub_00000001409997F0_Range tRange;
    tRange.pBegin = pPass->pFirst->pData;
    tRange.pEnd = pPass->pSecond->pData;
    pContext->pDevice->Submit(pPass->pSource, nullptr, nullptr, 2, &tRange);
}
