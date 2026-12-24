// 0x0000000141087E20: destroys the holder: drops the shared reference, then runs the generated message's destructor in place.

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
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern Message* ChannelId_default_instance_;   // 0x0000000141D207F0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Shared_141087E20
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    long nRefs;                             // 0x08
};

struct Bound_141087E20
{
    Message tMessage;                        // 0x00
    Shared_141087E20* pShared;              // 0x28
};

struct Holder_141087E20
{
    void* p00;                              // 0x00
    Bound_141087E20 tBound;                 // 0x08
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);

__forceinline void DestroyMessage_141087E20(Message* pObject)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != ChannelId_default_instance_)
    {
        pObject->pVtbl = (const char*)g_00000001416E0F88;
        if (pObject->pOwned)
            pObject->pOwned->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = (const char*)g_00000001416E0F88;
    sub_0000000140A02FE0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014167F0C8;
}

// 0x0000000141087E20
Holder_141087E20* sub_0000000141087E20(Holder_141087E20* pThis)
{
    Bound_141087E20* pBound = &pThis->tBound;
    Shared_141087E20* pShared = pBound->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->DeletingDestructor(1);
    DestroyMessage_141087E20(&pBound->tMessage);
    return pThis;
}
