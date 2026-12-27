// The Debug build's source for this function (Iblis-2R-Debug 0x14381F970) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14381FC70 {
struct Object_14381FC70;
struct Object_14381FC70
{
    long long n00;                          // 0x00
    long long n08;                          // 0x08
    void* _unk0x10[1];
    long long n18;                          // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int _unk0x2C;
};

extern "C" __declspec(dllimport) void* VirtualQuery(void*, void*, int);

static __forceinline bool sub_000000014381FC70(unsigned long long nArg1, unsigned long long* pArg2, long long* pArg3)
{
    Object_14381FC70 tLocal1;
    void* pLocal2 = VirtualQuery((void*)nArg1, &tLocal1, 48);
    if (!pLocal2)
        return false;
    if (tLocal1.n20 != 0x1000)
        return false;
    if (tLocal1.n28 != 0x20000)
        return false;
    if (tLocal1.n24 != 4)
        return false;
    *pArg2 = tLocal1.n00 + tLocal1.n18;
    if (*pArg2 <= nArg1)
        return false;
    *pArg3 = tLocal1.n08;
    pLocal2 = VirtualQuery((void*)*pArg3, &tLocal1, 48);
    if (!pLocal2)
        return false;
    if (tLocal1.n28 != 0x20000)
        return false;
    if (tLocal1.n00 != *pArg3)
        return false;
    unsigned long long nLocal3 = *pArg3 + tLocal1.n18;
    if (tLocal1.n20 == 0x1000 && nLocal3 == *pArg2)
    {
        *pArg3 = tLocal1.n08;
        return true;
    }
    if (tLocal1.n20 == 0x2000 && nLocal3 < *pArg2)
    {
        *pArg3 = tLocal1.n08;
        return true;
    }
    return false;
}

}
struct Object_14381F970;
struct Object_14381F970
{
    char _unk0x00[0x30];
    int n30;                                // 0x30
    char _unk0x34[0x64];
    void* p98;                              // 0x98
    char _unk0xA0[0x430];
};

static __forceinline bool sub_000000014381FC70(void* a0, void* a1, void* a2) { return dbg_14381FC70::sub_000000014381FC70((unsigned long long)(unsigned long long)a0, (unsigned long long*)a1, (long long*)a2); }
extern "C" __declspec(dllimport) void CloseHandle(void*);
extern "C" __declspec(dllimport) int GetCurrentThreadId();
extern "C" __declspec(dllimport) int GetThreadContext(void*, void*);
extern "C" __declspec(dllimport) void* OpenThread(int, int, int);
extern "C" __declspec(dllimport) void ResumeThread(void*);
extern "C" __declspec(dllimport) void RtlCaptureContext(void*);
extern "C" __declspec(dllimport) int SuspendThread(void*);

// 0x0000000140B6F8A0
bool sub_0000000140B6F8A0(int nArg1, long long* pArg2, long long* pArg3, void** pArg4)
{
    void* pLocal1 = nullptr;
    Object_14381F970 tLocal2;
    tLocal2.n30 = 0x100001;
    if (GetCurrentThreadId() == nArg1)
        RtlCaptureContext(&tLocal2);
    else
    {
        pLocal1 = OpenThread(74, 0, nArg1);
        if (!pLocal1)
            return false;
        if (SuspendThread(pLocal1) == -1)
        {
            CloseHandle(pLocal1);
            return false;
        }
        if (!GetThreadContext(pLocal1, &tLocal2))
        {
            ResumeThread(pLocal1);
            CloseHandle(pLocal1);
            return false;
        }
    }
    *pArg4 = tLocal2.p98;
    long long nLocal3;
    long long nLocal4;
    bool bLocal5 = sub_000000014381FC70(*pArg4, &nLocal4, &nLocal3);
    if (bLocal5)
    {
        *pArg3 = nLocal4;
        *pArg2 = nLocal4 - nLocal3;
    }
    if (pLocal1)
    {
        ResumeThread(pLocal1);
        CloseHandle(pLocal1);
    }
    return bLocal5;
}
