struct Target_00000001412EAEA0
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
    virtual void Send(void* pFirst, void* pSecond, unsigned long long nCode, void* pValue);
};

struct Context_00000001412EAEA0
{
    char aPad[0x210];
    Target_00000001412EAEA0 target;   // 0x210
};

struct Request_00000001412EAEA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Finish();
    Context_00000001412EAEA0* pContext;   // 0x08
    void* pFirst;                         // 0x10
    void* pSecond;                        // 0x18
    void Run(void** ppValue);
};

// 0x00000001412EAEA0
void Request_00000001412EAEA0::Run(void** ppValue)
{
    pContext->target.Send(pFirst, pSecond, 0x600000009ull, *ppValue);
    Finish();
}
