extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

struct CallbackList_140EC44E0
{
    void sub_0000000140EC44E0(void* pArgument);   // 0x0000000140EC44E0
    char aData[0x18];
};

struct Target_140EC4490
{
    char pad000[0x320];
    CallbackList_140EC44E0 first;                 // 0x320
    CallbackList_140EC44E0 second;                // 0x338
};

void sub_0000000140E77ED0(Target_140EC4490* pTarget);   // 0x0000000140E77ED0

struct Owner_140EC4490
{
    char pad00[0x60];
    Target_140EC4490* pTarget;              // 0x60
    void** phEvent;                         // 0x68
};

// 0x0000000140EC4490
void sub_0000000140EC4490(Owner_140EC4490* pOwner)
{
    sub_0000000140E77ED0(pOwner->pTarget);
    (&pOwner->pTarget->first)->sub_0000000140EC44E0((void*)pOwner->pTarget);
    SetEvent(*pOwner->phEvent);
    (&pOwner->pTarget->second)->sub_0000000140EC44E0((void*)pOwner->pTarget);
}
