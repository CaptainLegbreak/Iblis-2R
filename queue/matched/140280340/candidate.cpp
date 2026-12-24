typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#pragma intrinsic(__va_start)

struct _iobuf;
struct SRWLock_140280340 { void* pPtr; };

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLock_140280340* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLock_140280340* pLock);

extern _iobuf* g_0000000141DEBFE8;   // 0x0000000141DEBFE8
extern SRWLock_140280340 g_0000000141DEC7E8;   // 0x0000000141DEC7E8

void sub_00000001402800F0(_iobuf* pFile, int nA, int nB, int nC, int nD, const char* szFile, int nLine, const char* szFormat, va_list pArgs);   // 0x00000001402800F0

// Writes one formatted line to the open log file under its lock.
// 0x0000000140280340
void sub_0000000140280340(int nA, int nB, int nC, int nD, const char* szFile, int nLine, const char* szFormat, ...)
{
    if (g_0000000141DEBFE8)
    {
        AcquireSRWLockExclusive(&g_0000000141DEC7E8);
        va_list pArgs;
        __va_start(&pArgs, szFormat);
        // the callee never reads its first argument and the call sets none, so what was passed isn't known: nullptr here
        sub_00000001402800F0(nullptr, nA, nB, nC, nD, szFile, nLine, szFormat, pArgs);
        ReleaseSRWLockExclusive(&g_0000000141DEC7E8);
    }
}
