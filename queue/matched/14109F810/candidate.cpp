// 0x000000014109F810: destroys the message with a callback: the callback first, then the generated message part.

struct Callable_0000000140093760
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Function_14109F810
{
    union { unsigned long long nWord; unsigned char nTag; };
};

struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_00000001411DA7B0
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned* pOwned;                          // 0x18
    Function_14109F810 tCallback;           // 0x20
};

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416FB030[];   // 0x00000001416FB030
extern Deletable_00000001411DA7B0* AddRecentPlayersRequest_default_instance_;   // 0x0000000141D20FC0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x000000014109F810
void sub_000000014109F810(Deletable_00000001411DA7B0* pObject)
{
    Function_14109F810* pCallback = &pObject->tCallback;
    Callable_0000000140093760* pTarget;
    if (pCallback->nTag & 1)
        pTarget = (Callable_0000000140093760*)(pCallback->nWord & ~1ull);
    else
        pTarget = (Callable_0000000140093760*)pCallback;
    if (pTarget)
    {
        pTarget->Destroy(false);
        sub_000000014005EF70((Tagged14005F1C0*)pCallback);
    }
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != AddRecentPlayersRequest_default_instance_)
    {
        pObject->pVtbl = g_00000001416FB030;
        if (pObject->pOwned)
            pObject->pOwned->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = g_00000001416FB030;
    sub_0000000140A02FE0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014167F0C8;
}
