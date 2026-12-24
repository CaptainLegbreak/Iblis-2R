struct IOwned1410ED610
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern void* g_00000001416E5810[];   // 0x00000001416E5810
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Array_140B8F940;
void sub_0000000140B8F940(Array_140B8F940* pArray);   // 0x0000000140B8F940

struct Member141069330
{
    char aData[0x18];

    ~Member141069330() { sub_0000000140B8F940((Array_140B8F940*)aData); }
};

struct Message1410ED610
{
    const void* pVtbl;              // 0x00 (offsets within the member at 0x40)
    void* pMetadata;                // 0x08

    ~Message1410ED610()
    {
        pVtbl = ((char*)g_00000001416E5810);
        sub_0000000140A02FE0(&pMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

struct Object141069330
{
    Tagged14005F1C0 tSlot;              // 0x00 bit 0: heap-owned object
    char pad08[0x20];                   // 0x08
    Member141069330 tMember;            // 0x28
    Message1410ED610 tMessage;          // 0x40
};

// Destructor: tears down the embedded message (its metadata, under the derived then the base vtable) and the
// member before it, then destroys the slot's object.
// 0x0000000141069330
void sub_0000000141069330(Object141069330* pObject)
{
    pObject->tMessage.~Message1410ED610();
    pObject->tMember.~Member141069330();
    IOwned1410ED610* pOwned;
    if (pObject->tSlot.bHeap)
    {
        pOwned = (IOwned1410ED610*)(pObject->tSlot.nValue & ~1ull);
        if (pOwned)
        {
            goto Destroy;
        }
        return;
    }
    pOwned = (IOwned1410ED610*)&pObject->tSlot;
Destroy:
    pOwned->Destroy(0);
    sub_000000014005EF70(&pObject->tSlot);
}
