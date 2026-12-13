class Child_140CC84C0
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

struct Object_140CC84C0
{
    char pad00[0x58];
    Child_140CC84C0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

void sub_0000000140CC8F10(Object_140CC84C0* pObject);   // 0x0000000140CC8F10
void sub_0000000140CC9010(Object_140CC84C0* pObject);   // 0x0000000140CC9010
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600

// 0x0000000140CC84C0
void sub_0000000140CC84C0(Object_140CC84C0* pObject)
{
    Child_140CC84C0** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_140CC84C0** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Update();
    }

    sub_0000000140CC8F10(pObject);
    sub_0000000140CC9010(pObject);
    sub_000000014066E600(pObject);
}
