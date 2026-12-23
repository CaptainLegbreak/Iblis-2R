extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Guard_14093E9A0
{
    long volatile* pLock;
};

struct Delegate_140F0F2C0
{
    void (*pfnCallback)();
    void (*pfnInvoke)(void (*pfnCallback)());
};

struct SharedLock_14093E9A0;
extern SharedLock_14093E9A0 g_0000000141EBB160;   // 0x0000000141EBB160
extern void* g_0000000141EBB150;   // 0x0000000141EBB150

struct SharedLock_14093E9A0;
Guard_14093E9A0* sub_000000014093E9A0(Guard_14093E9A0* pThis,SharedLock_14093E9A0* pLock);   // 0x000000014093E9A0
struct Index_140F0F2C0;
struct Array_140F0F2C0;
Index_140F0F2C0* sub_0000000140F0F2C0(Array_140F0F2C0* pArray, Index_140F0F2C0* pIndex, const Delegate_140F0F2C0* pDelegate);   // 0x0000000140F0F2C0
void sub_0000000140F14BF0();   // 0x0000000140F14BF0
void sub_0000000140F14CC0(void (*pfnCallback)());   // 0x0000000140F14CC0

// 0x0000000140F14C40
bool sub_0000000140F14C40()
{
    Delegate_140F0F2C0 call;
    call.pfnInvoke = sub_0000000140F14CC0;
    call.pfnCallback = sub_0000000140F14BF0;
    Guard_14093E9A0 guard;
    sub_000000014093E9A0(&guard, &g_0000000141EBB160);
    unsigned char nResult;
    sub_0000000140F0F2C0((Array_140F0F2C0*)((char*)&g_0000000141EBB150), (Index_140F0F2C0*)&nResult, (const Delegate_140F0F2C0*)&call);
    _mm_mfence();
    _InterlockedExchange(guard.pLock, 0);
    return true;
}
