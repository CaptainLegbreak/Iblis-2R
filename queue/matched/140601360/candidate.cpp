// When enabled, updates the embedded listener at +0x2C8, then (when active) every active child in the list.
struct Child_140601360
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Update();
    char unk0x08[0x49];
    bool bActive;   // 0x51
};
struct Listener_140601360
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Update();
};
struct Object_140601360
{
    char unk0x00[0x51];
    bool bActive;   // 0x51
    char unk0x52[0x06];
    Child_140601360** pChildren;   // 0x58
    long long nChildren;   // 0x60
    char unk0x68[0x260];
    char aListener[0x3B4];   // 0x2C8
    bool bEnabled;   // 0x67C
};

// 0x0000000140601360
void sub_0000000140601360(Object_140601360* pThis)
{
    if (pThis->bEnabled)
    {
        reinterpret_cast<Listener_140601360*>(pThis->aListener)->Update();
        if (pThis->bActive)
        {
            Child_140601360** pEnd = pThis->pChildren + pThis->nChildren;
            for (Child_140601360** p = pThis->pChildren; p != pEnd; ++p)
            {
                if ((*p)->bActive)
                {
                    (*p)->Update();
                }
            }
        }
    }
}
