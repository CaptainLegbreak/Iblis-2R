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

struct Owner_140A566E0;
void sub_0000000140A566E0(Owner_140A566E0* pThis);   // 0x0000000140A566E0

// 0x0000000140A42650
void sub_0000000140A42650(Owner* pThis, void* pItem)
{
    if (pItem)
    {
        Listener* pListener = pThis->pListener;
        sub_0000000140A566E0((Owner_140A566E0*)pItem);
        pListener->OnItem(pItem);
    }
}
