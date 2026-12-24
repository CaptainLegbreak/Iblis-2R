struct IOwned141103020
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern void* g_00000001416E5410[];   // 0x00000001416E5410
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Message141103020
{
    const void* pVtbl;              // 0x00 (offsets within the member at 0x28)
    void* pMetadata;                // 0x08
    char pad10[8];                  // 0x10
    char tList0[0x18];              // 0x18
    char tList1[0x18];              // 0x30

    ~Message141103020()
    {
        pVtbl = (const char*)g_00000001416E5410;
        sub_00000001406B4820((Array_1406B4820*)tList1);
        sub_00000001406B4820((Array_1406B4820*)tList0);
        sub_0000000140A02FE0(&pMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

struct Object14107EC60
{
    Tagged14005F1C0 tSlot;              // 0x00 bit 0: heap-owned object
    char pad08[0x20];                   // 0x08
    Message141103020 tMessage;          // 0x28
};

// Destructor: tears down the embedded message (its two lists and its metadata, under the derived then the base
// vtable), then destroys the slot's object.
// 0x000000014107EC60
void sub_000000014107EC60(Object14107EC60* pObject)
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
    sub_000000014005EF70(&pObject->tSlot);
}
