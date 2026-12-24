class Child_140C4D2B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();

    char pad08[0x48];
    bool bActive;                           // 0x50
};

struct Object_140C4D2B0
{
    char pad00[0x58];
    Child_140C4D2B0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

void sub_0000000140C4DD00(Object_140C4D2B0* pObject);   // 0x0000000140C4DD00
void sub_0000000140C4DE00(Object_140C4D2B0* pObject);   // 0x0000000140C4DE00
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0

// 0x0000000140C4D2B0
void sub_0000000140C4D2B0(Object_140C4D2B0* pObject)
{
    Child_140C4D2B0** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_140C4D2B0** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Update();
    }

    sub_0000000140C4DD00(pObject);
    sub_0000000140C4DE00(pObject);
    sub_00000001405FECC0(pObject);
}
