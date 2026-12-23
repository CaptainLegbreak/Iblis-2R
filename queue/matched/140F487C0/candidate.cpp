extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

struct CallbackList_140F48810
{
    void sub_0000000140F48810(void* pArgument);   // 0x0000000140F48810
    char aData[0x18];
};

struct Target_140F487C0
{
    char pad000[0x320];
    CallbackList_140F48810 first;                 // 0x320
    CallbackList_140F48810 second;                // 0x338
};

void sub_0000000140EFC200(Target_140F487C0* pTarget);   // 0x0000000140EFC200

struct Owner_140F487C0
{
    char pad00[0x60];
    Target_140F487C0* pTarget;              // 0x60
    void** phEvent;                         // 0x68
};

// 0x0000000140F487C0
void sub_0000000140F487C0(Owner_140F487C0* pOwner)
{
    sub_0000000140EFC200(pOwner->pTarget);
    (&pOwner->pTarget->first)->sub_0000000140F48810((void*)pOwner->pTarget);
    SetEvent(*pOwner->phEvent);
    (&pOwner->pTarget->second)->sub_0000000140F48810((void*)pOwner->pTarget);
}
