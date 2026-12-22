struct IOwned1410ED610
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern void* g_00000001417D2E00[];   // 0x00000001417D2E00
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Array_140C0A610;
void sub_0000000140C0A610(Array_140C0A610* pArray);   // 0x0000000140C0A610

struct Member1410ED610
{
    char aData[0x18];

    ~Member1410ED610() { sub_0000000140C0A610((Array_140C0A610*)aData); }
};

struct Message1410ED610
{
    const void* pVtbl;              // 0x00 (offsets within the member at 0x40)
    void* pMetadata;                // 0x08

    ~Message1410ED610()
    {
        pVtbl = ((char*)g_00000001417D2E00);
        sub_0000000140A7CCF0(&pMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct Object1410ED610
{
    Tagged14005F1C0 tSlot;              // 0x00 bit 0: heap-owned object
    char pad08[0x20];                   // 0x08
    Member1410ED610 tMember;            // 0x28
    Message1410ED610 tMessage;          // 0x40
};

// Destructor: tears down the embedded message (its metadata, under the derived then the base vtable) and the
// member before it, then destroys the slot's object.
// 0x00000001410ED610
void sub_00000001410ED610(Object1410ED610* pObject)
{
    pObject->tMessage.~Message1410ED610();
    pObject->tMember.~Member1410ED610();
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
    sub_000000014005F1C0(&pObject->tSlot);
}
