extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#pragma intrinsic(__va_start)

struct _iobuf;
struct SRWLock_1402C9820 { void* pPtr; };

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLock_1402C9820* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLock_1402C9820* pLock);

extern _iobuf* g_0000000141EDBA48;   // 0x0000000141EDBA48
extern SRWLock_1402C9820 g_0000000141EDBB70;   // 0x0000000141EDBB70

void sub_00000001402C95D0(_iobuf* pFile, int nA, int nB, int nC, int nD, const char* szFile, int nLine, const char* szFormat, va_list pArgs);   // 0x00000001402C95D0

// Writes one formatted line to the open log file under its lock.
// 0x00000001402C9820
void sub_00000001402C9820(int nA, int nB, int nC, int nD, const char* szFile, int nLine, const char* szFormat, ...)
{
    if (g_0000000141EDBA48)
    {
        AcquireSRWLockExclusive(&g_0000000141EDBB70);
        va_list pArgs;
        __va_start(&pArgs, szFormat);
        // non-original: the original has something here that keeps the compiler from moving memory accesses across.
        _ReadWriteBarrier();
        sub_00000001402C95D0(g_0000000141EDBA48, nA, nB, nC, nD, szFile, nLine, szFormat, pArgs);
        ReleaseSRWLockExclusive(&g_0000000141EDBB70);
    }
}
