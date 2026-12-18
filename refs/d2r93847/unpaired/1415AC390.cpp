// FMOD (fmod4) OS wrapper: leaves the critical section; 37 (invalid parameter) when there is none, else 0 (FMOD_OK).

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* pCriticalSection);

// 0x00000001415AC390
int sub_00000001415AC390(void* pCriticalSection)
{
    if (!pCriticalSection)
    {
        return 37;
    }

    LeaveCriticalSection(pCriticalSection);
    return 0;
}
