// Starts a thread on the function with the argument (_beginthreadex, default stack, running); null when it fails
// (0 or -1).

typedef unsigned long long uintptr_t;
extern "C" uintptr_t __cdecl _beginthreadex(void* pSecurity, unsigned int nStackSize, unsigned int (__stdcall* pfStart)(void*), void* pArg, unsigned int nInitFlag, unsigned int* pThreadId);

// 0x00000001411F2380
void* sub_00000001411F2380(unsigned int (__stdcall* pfStart)(void*), void* pArg)
{
    const uintptr_t hThread = _beginthreadex(nullptr, 0, pfStart, pArg, 0, nullptr);
    if (hThread != 0 && hThread != static_cast<uintptr_t>(-1))
    {
        return reinterpret_cast<void*>(hThread);
    }

    return nullptr;
}
