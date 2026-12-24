struct IHolder
{
    virtual void Destroy(int bFree);
};

// Optional value: the stored object lives inline, or on the heap when the low bit of the first word is set.
struct OptionalHolder
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };
    char unk0x08[0x28 - 0x08];
    bool bEngaged;                          // 0x28
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// 0x000000014074FF80
void sub_000000014074FF80(OptionalHolder* pHolder)
{
    if (pHolder->bEngaged)
    {
        IHolder* pValue = pHolder->bOnHeap ? (IHolder*)(pHolder->nStorage & ~1ull) : (IHolder*)pHolder;
        if (pValue)
        {
            pValue->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)pHolder);
        }
    }

    pHolder->bEngaged = false;
}
