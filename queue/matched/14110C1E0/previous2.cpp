// 0x000000014110C1E0: destroys the holder: drops the shared reference, then runs the generated message's destructor in place.

struct Owned;
struct Message
{
    const void* pVtbl;
    char aMembers[0x10];
    struct Owned* pOwned;   // 0x18
    char unk0x20[8];
};
struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern const char g_00000001417CE390[];   // 0x00000001417CE390
extern Message* ChannelId_default_instance_;   // 0x0000000141E0F9B8
// iblis: differs the default instance of this message, compared with the object being destroyed
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Shared_14110C1E0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    long nRefs;                             // 0x08
};

struct Bound_14110C1E0
{
    Message tMessage;                        // 0x00
    Shared_14110C1E0* pShared;              // 0x28
};

struct Holder_14110C1E0
{
    void* p00;                              // 0x00
    Bound_14110C1E0 tBound;                 // 0x08
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);

__forceinline void DestroyMessage_14110C1E0(Message* pObject)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != ChannelId_default_instance_)
    {
        pObject->pVtbl = g_00000001417CE390;
        if (pObject->pOwned)
            pObject->pOwned->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = g_00000001417CE390;
    sub_0000000140A7CCF0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014176C5F0;
}

// 0x000000014110C1E0
Holder_14110C1E0* sub_000000014110C1E0(Holder_14110C1E0* pThis)
{
    Bound_14110C1E0* pBound = &pThis->tBound;
    Shared_14110C1E0* pShared = pBound->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->DeletingDestructor(1);
    DestroyMessage_14110C1E0(&pBound->tMessage);
    return pThis;
}
