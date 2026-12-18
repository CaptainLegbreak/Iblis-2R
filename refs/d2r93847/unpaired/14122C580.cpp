// Initializes the critical section at the start of the object and reports success.

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);

// 0x000000014122C580
bool sub_000000014122C580(void* pCriticalSection)
{
    InitializeCriticalSection(pCriticalSection);
    return true;
}
