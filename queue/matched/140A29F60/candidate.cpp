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

void sub_0000000140A2D400(void* pItem);   // 0x0000000140A2D400

// 0x0000000140A29F60
void sub_0000000140A29F60(Owner* pThis, void* pItem)
{
    if (pItem)
    {
        Listener* pListener = pThis->pListener;
        sub_0000000140A2D400(pItem);
        pListener->OnItem(pItem);
    }
}
