struct IOwned1410E8A80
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

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct D2Object14118BF90Strc;
void sub_000000014118BF90(D2Object14118BF90Strc* pArray);   // 0x000000014118BF90

struct Member1410647B0
{
    char aData[0x18];

    ~Member1410647B0() { sub_000000014118BF90((D2Object14118BF90Strc*)aData); }
};

struct Message1410E8A80
{
    const void* pVtbl;              // 0x00 (offsets within the member at 0x60)
    void* pMetadata;                // 0x08

    ~Message1410E8A80()
    {
        pVtbl = ((char*)g_00000001416DE3E8);
        sub_0000000140A02FE0(&pMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

struct Object1410647B0
{
    Tagged14005F1C0 tSlot;              // 0x00 bit 0: heap-owned object
    char pad08[0x20];                   // 0x08
    Member1410647B0 tMember;            // 0x28
    char pad40[0x20];                   // 0x40
    Message1410E8A80 tMessage;          // 0x60
};

// Destructor: tears down the embedded message (its metadata, under the derived then the base vtable) and the
// member before it, then destroys the slot's object.
// 0x00000001410647B0
void sub_00000001410647B0(Object1410647B0* pObject)
{
    pObject->tMessage.~Message1410E8A80();
    pObject->tMember.~Member1410647B0();
    IOwned1410E8A80* pOwned;
    if (pObject->tSlot.bHeap)
    {
        pOwned = (IOwned1410E8A80*)(pObject->tSlot.nValue & ~1ull);
        if (pOwned)
        {
            goto Destroy;
        }
        return;
    }
    pOwned = (IOwned1410E8A80*)&pObject->tSlot;
Destroy:
    pOwned->Destroy(0);
    sub_000000014005EF70(&pObject->tSlot);
}
