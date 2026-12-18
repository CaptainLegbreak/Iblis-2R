// Tries to enter the critical section at the start of the object.

extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(void* pCriticalSection);

// 0x000000014122C5F0
bool sub_000000014122C5F0(void* pCriticalSection)
{
    return TryEnterCriticalSection(pCriticalSection) != 0;
}
