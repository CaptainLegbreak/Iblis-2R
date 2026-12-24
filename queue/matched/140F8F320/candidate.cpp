struct sub_0000000140F8F320Unit;

struct sub_0000000140F8F320Listener
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7(int nEvent, sub_0000000140F8F320Unit* pUnit, void* pSource);
};

struct sub_0000000140F8F320Inner { char pad0[0x58]; sub_0000000140F8F320Listener* pListener; };
struct sub_00000001410135F0Data { char pad0[0x10]; sub_0000000140F8F320Inner* pInner; };
struct sub_0000000140F8F320Unit { char pad0[0x98]; sub_00000001410135F0Data* pData; };

// 0x0000000140F8F320
void sub_0000000140F8F320(void* pThis, sub_0000000140F8F320Unit* pUnit)
{
    if (pUnit)
    {
        sub_0000000140F8F320Listener* pListener = pUnit->pData->pInner->pListener;
        if (pListener)
            pListener->Slot7(2, pUnit, pThis);
    }
}
