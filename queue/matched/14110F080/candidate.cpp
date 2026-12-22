// Under the owner's lock, hands the request's options (or the default instance's) to the worker together with the
// owner's state block.
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct D2Object140C60C80Strc
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
};

struct Request_14110F080
{
    char pad00[0x28];
    D2Object140C60C80Strc* pOptions;        // 0x28
};

extern Request_14110F080* ChannelAddedNotification_default_instance_;   // 0x0000000141E0FDD0
extern D2Object140C60C80Strc* ChannelDescription_default_instance_;   // 0x0000000141E0F9C0

struct Owner_14110F080
{
    char pad00[0x40];
    char aState[0x28];                  // 0x40
    CRITICAL_SECTION tLock;             // 0x68
};

void sub_0000000141107BD0(Owner_14110F080* pOwner, void* pState, void* pValue);   // 0x0000000141107BD0

struct Handle_14110F080
{
    const void* pVtbl;
    Owner_14110F080* pOwner;            // 0x08
};

// 0x000000014110F080
void sub_000000014110F080(Handle_14110F080* pHandle, const Request_14110F080* pRequest)
{
    Owner_14110F080* pOwner = pHandle->pOwner;
    EnterCriticalSection(&pOwner->tLock);
    const D2Object140C60C80Strc* pOptions = pRequest->pOptions;
    if (!pOptions)
        pOptions = ChannelAddedNotification_default_instance_->pOptions;
    void* pValue = pOptions->p18;
    if (!pValue)
        pValue = ChannelDescription_default_instance_->p18;
    sub_0000000141107BD0(pOwner, pOwner->aState, pValue);
    LeaveCriticalSection(&pOwner->tLock);
}
