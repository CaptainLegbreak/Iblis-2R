struct sub_0000000140F8F350Unit;

struct sub_0000000140F8F350Listener
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7(int nEvent, sub_0000000140F8F350Unit* pUnit, void* pSource);
};

struct sub_0000000140F8F350Inner { char pad0[0x58]; sub_0000000140F8F350Listener* pListener; };
struct sub_0000000141013620Data { char pad0[0x10]; sub_0000000140F8F350Inner* pInner; };
struct sub_0000000140F8F350Unit { char pad0[0x98]; sub_0000000141013620Data* pData; };

// 0x0000000140F8F350
void sub_0000000140F8F350(void* pThis, sub_0000000140F8F350Unit* pUnit)
{
    if (pUnit)
    {
        sub_0000000140F8F350Listener* pListener = pUnit->pData->pInner->pListener;
        if (pListener)
            pListener->Slot7(3, pUnit, pThis);
    }
}
