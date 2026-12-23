struct IOwned141103020
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern void* g_00000001417D2968[];   // 0x00000001417D2968
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Message141103020
{
    const void* pVtbl;              // 0x00 (offsets within the member at 0x28)
    void* pMetadata;                // 0x08
    char pad10[8];                  // 0x10
    char tList0[0x18];              // 0x18
    char tList1[0x18];              // 0x30

    ~Message141103020()
    {
        pVtbl = (const char*)g_00000001417D2968;
        sub_0000000140724520((Array_140724520*)tList1);
        sub_0000000140724520((Array_140724520*)tList0);
        sub_0000000140A7CCF0(&pMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct Object141103020
{
    Tagged14005F1C0 tSlot;              // 0x00 bit 0: heap-owned object
    char pad08[0x20];                   // 0x08
    Message141103020 tMessage;          // 0x28
};

// Destructor: tears down the embedded message (its two lists and its metadata, under the derived then the base
// vtable), then destroys the slot's object.
// 0x0000000141103020
void sub_0000000141103020(Object141103020* pObject)
{
    pObject->tMessage.~Message141103020();
    IOwned141103020* pOwned;
    if (pObject->tSlot.bHeap)
    {
        pOwned = (IOwned141103020*)(pObject->tSlot.nValue & ~1ull);
        if (pOwned)
        {
            goto Destroy;
        }
        return;
    }
    pOwned = (IOwned141103020*)&pObject->tSlot;
Destroy:
    pOwned->Destroy(0);
    sub_000000014005F1C0(&pObject->tSlot);
}
