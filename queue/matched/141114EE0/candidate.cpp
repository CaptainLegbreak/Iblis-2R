// 0x0000000141114EE0: destroys the message with a callback: the callback first, then the generated message part.

struct Callable_00000001400A4060
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Function_141114EE0
{
    union { unsigned long long nWord; unsigned char nTag; };
};

struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_141114EE0
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x18];                    // 0x08
    Owned* pOwned;                          // 0x20
    Function_141114EE0 tCallback;           // 0x28
};

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417E4530[];   // 0x00000001417E4530
extern void* AcceptInvitationRequest_default_instance_;   // 0x0000000141E100A8
// iblis: differs the default instance of this message, compared with the object being destroyed
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x0000000141114EE0
void sub_0000000141114EE0(Message_141114EE0* pObject)
{
    Function_141114EE0* pCallback = &pObject->tCallback;
    Callable_00000001400A4060* pTarget;
    if (pCallback->nTag & 1)
        pTarget = (Callable_00000001400A4060*)(pCallback->nWord & ~1ull);
    else
        pTarget = (Callable_00000001400A4060*)pCallback;
    if (pTarget)
    {
        pTarget->Destroy(false);
        sub_000000014005F1C0((Tagged14005F1C0*)pCallback);
    }
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != (Message_141114EE0*)AcceptInvitationRequest_default_instance_)
    {
        pObject->pVtbl = g_00000001417E4530;
        if (pObject->pOwned)
            pObject->pOwned->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = g_00000001417E4530;
    sub_0000000140A7CCF0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014176C5F0;
}
