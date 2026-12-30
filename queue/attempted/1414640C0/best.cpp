// iblis: std:c++17
// argument 4 of sub_0000000141464340: never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
int sub_000000014144F570();   // 0x000000014144F570
struct String_1400357E0;
struct Owner_0000000141462AA0
{
    void Add(void* pKey, void* pValue);   // 0x0000000141462AA0
};
extern "C" char __iso_volatile_load8(const volatile char* pAddress);
#pragma intrinsic(__iso_volatile_load8)

struct State_141464020
{
    char a00[0x10];
    char bStopped;                              // 0x10: other threads set it; read without ordering, as the library writes it
    char a11[2];
    bool bEnabled;                              // 0x13

    __forceinline bool IsOpen() const { return __iso_volatile_load8(&bStopped) == 0 && bEnabled; }
};
struct Enqueuer_141464170;
bool sub_0000000141464340(Enqueuer_141464170* pThis, const String_1400357E0& tFirst, const String_1400357E0& tSecond, const String_1400357E0& tData, int nUnused, void* pContext);   // 0x0000000141464340
struct Enqueuer_141464170
{
    char a00[0x18];
    State_141464020* pState;                    // 0x18
    Owner_0000000141462AA0* pMetrics;                // 0x20

    bool sub_00000001414640C0(const String_1400357E0& tFirst, const String_1400357E0& tSecond, const String_1400357E0& tData, void* pContext);
};

// Queues bytes under two names with a context, or counts them as rejected while the queue is closed.
// 0x00000001414640C0
bool Enqueuer_141464170::sub_00000001414640C0(const String_1400357E0& tFirst, const String_1400357E0& tSecond, const String_1400357E0& tData, void* pContext)
{
    if (sub_000000014144F570())
        sub_000000014144F570();
    if (pState->IsOpen())
        return sub_0000000141464340(this, tFirst, tSecond, tData, 0, pContext);
    pMetrics->Add((void*)&tFirst, (void*)&tSecond);
    if (sub_000000014144F570())
        sub_000000014144F570();
    return false;
}
