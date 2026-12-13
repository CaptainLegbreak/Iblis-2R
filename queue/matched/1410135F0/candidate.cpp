struct sub_00000001410135F0Unit;

struct sub_00000001410135F0Listener
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7(int nEvent, sub_00000001410135F0Unit* pUnit, void* pSource);
};

struct sub_00000001410135F0Inner { char pad0[0x58]; sub_00000001410135F0Listener* pListener; };
struct sub_00000001410135F0Data { char pad0[0x10]; sub_00000001410135F0Inner* pInner; };
struct sub_00000001410135F0Unit { char pad0[0x98]; sub_00000001410135F0Data* pData; };

// 0x00000001410135F0
void sub_00000001410135F0(void* pThis, sub_00000001410135F0Unit* pUnit)
{
    if (pUnit)
    {
        sub_00000001410135F0Listener* pListener = pUnit->pData->pInner->pListener;
        if (pListener)
            pListener->Slot7(2, pUnit, pThis);
    }
}
