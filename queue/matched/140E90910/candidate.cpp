extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Guard_1408CD130
{
    long volatile* pLock;
};

struct Delegate_140E8AF90
{
    void (*pfnCallback)();
    void (*pfnInvoke)(void (*pfnCallback)());
};

struct SharedLock_1408CD130;
extern SharedLock_1408CD130 g_0000000141DCBD90;   // 0x0000000141DCBD90
extern void* g_0000000141DCBD80;   // 0x0000000141DCBD80

struct SharedLock_1408CD130;
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pThis,SharedLock_1408CD130* pLock);   // 0x00000001408CD130
struct Index_140E8AF90;
struct Array_140E8AF90;
Index_140E8AF90* sub_0000000140E8AF90(Array_140E8AF90* pArray, Index_140E8AF90* pIndex, const Delegate_140E8AF90* pDelegate);   // 0x0000000140E8AF90
void sub_0000000140E908C0();   // 0x0000000140E908C0
void sub_0000000140E90990(void (*pfnCallback)());   // 0x0000000140E90990

// 0x0000000140E90910
bool sub_0000000140E90910()
{
    Delegate_140E8AF90 call;
    call.pfnInvoke = sub_0000000140E90990;
    call.pfnCallback = sub_0000000140E908C0;
    Guard_1408CD130 guard;
    sub_00000001408CD130(&guard, &g_0000000141DCBD90);
    unsigned char nResult;
    sub_0000000140E8AF90((Array_140E8AF90*)((char*)&g_0000000141DCBD80), (Index_140E8AF90*)&nResult, (const Delegate_140E8AF90*)&call);
    _mm_mfence();
    _InterlockedExchange(guard.pLock, 0);
    return true;
}
