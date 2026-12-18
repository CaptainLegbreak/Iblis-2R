// Initializes the lock (an SRW lock at its start) and reports success.

struct D2LogLockStrc;

extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pLock);

// 0x000000014122AD70
bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock)
{
    InitializeSRWLock(pLock);
    return true;
}
