// Tries to take the SRW lock at the start of the object exclusively.

extern "C" __declspec(dllimport) unsigned char __stdcall TryAcquireSRWLockExclusive(void* pLock);

// 0x000000014122ADA0
bool sub_000000014122ADA0(void* pLock)
{
    return TryAcquireSRWLockExclusive(pLock) == 1;
}
