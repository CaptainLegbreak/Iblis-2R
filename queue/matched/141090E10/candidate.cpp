// Destructor body: destroys the object held in the small-buffer slot at +0x20 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, then the message's metadata, resetting the vtable to the base's.
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_00000001416F6440[];   // 0x00000001416F6440
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Object_141090E10
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[0x10];
    sub_0000000140064930_Slot tSlot;        // 0x20
};

// 0x0000000141090E10
void sub_0000000141090E10(Object_141090E10* pObject)
{
    sub_0000000140064930_Object* pHeld = (*(unsigned char*)&pObject->tSlot & 1)
        ? (sub_0000000140064930_Object*)(pObject->tSlot.nTagged & ~1ull)
        : (sub_0000000140064930_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
    pObject->pVtbl = g_00000001416F6440;
    sub_0000000140A02FE0(&pObject->pMetadata);
    pObject->pVtbl = g_000000014167F0C8;
}
