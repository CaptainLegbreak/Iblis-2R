// 0x0000000141090A00: destroys the message with a callback: the callback first, then the generated message part.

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

struct Function_141090A00
{
    union { unsigned long long nWord; unsigned char nTag; };
};

struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_141090A00
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x18];                    // 0x08
    Owned* pOwned;                          // 0x20
    Function_141090A00 tCallback;           // 0x28
};

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416F6EF0[];   // 0x00000001416F6EF0
extern void* AcceptInvitationRequest_default_instance_;   // 0x0000000141D20E50
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x0000000141090A00
void sub_0000000141090A00(Message_141090A00* pObject)
{
    Function_141090A00* pCallback = &pObject->tCallback;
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
    if (pObject != (Message_141090A00*)AcceptInvitationRequest_default_instance_)
    {
        pObject->pVtbl = g_00000001416F6EF0;
        if (pObject->pOwned)
            pObject->pOwned->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = g_00000001416F6EF0;
    sub_0000000140A02FE0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014167F0C8;
}
