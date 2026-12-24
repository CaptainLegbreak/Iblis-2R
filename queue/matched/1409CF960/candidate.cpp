class Listener
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnItem(void* pItem);
};

struct Owner
{
    void* pVtable;
    void* pUnknown;
    Listener* pListener;
};

struct Owner_1409E39F0;
void sub_00000001409E39F0(Owner_1409E39F0* pThis);   // 0x00000001409E39F0

// 0x00000001409CF960
void sub_00000001409CF960(Owner* pThis, void* pItem)
{
    if (pItem)
    {
        Listener* pListener = pThis->pListener;
        sub_00000001409E39F0((Owner_1409E39F0*)pItem);
        pListener->OnItem(pItem);
    }
}
