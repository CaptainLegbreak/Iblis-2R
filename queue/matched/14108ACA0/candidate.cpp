// Under the owner's lock, hands the request's options (or the default instance's) to the worker together with the
// owner's state block.
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct D2Object140BE5870Strc
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
};

struct Request_14108ACA0
{
    char pad00[0x28];
    D2Object140BE5870Strc* pOptions;        // 0x28
};

extern Request_14108ACA0* ChannelAddedNotification_default_instance_;   // 0x0000000141D20BA0
extern D2Object140BE5870Strc* ChannelDescription_default_instance_;   // 0x0000000141D20800

struct Message_00000001410F2100;
struct Message_0000000141118C70;
struct Owner_141083810
{
    void sub_0000000141083810(const Message_00000001410F2100& tFirst, const Message_0000000141118C70& tSecond);   // 0x0000000141083810
    char pad00[0x40];
    char aState[0x28];                  // 0x40
    CRITICAL_SECTION tLock;             // 0x68
};


struct Handle_14108ACA0
{
    const void* pVtbl;
    Owner_141083810* pOwner;            // 0x08
};

// 0x000000014108ACA0
void sub_000000014108ACA0(Handle_14108ACA0* pHandle, const Request_14108ACA0* pRequest)
{
    Owner_141083810* pOwner = pHandle->pOwner;
    EnterCriticalSection(&pOwner->tLock);
    const D2Object140BE5870Strc* pOptions = pRequest->pOptions;
    if (!pOptions)
        pOptions = ChannelAddedNotification_default_instance_->pOptions;
    void* pValue = pOptions->p18;
    if (!pValue)
        pValue = ChannelDescription_default_instance_->p18;
    pOwner->sub_0000000141083810(*(const Message_00000001410F2100*)pOwner->aState, *(const Message_0000000141118C70*)pValue);
    LeaveCriticalSection(&pOwner->tLock);
}
