struct _RTL_SRWLOCK
{
	void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Control_140B431C0;

void sub_0000000140B437E0(Control_140B431C0* pControl, void* p);   // 0x0000000140B437E0

extern Control_140B431C0* g_0000000141996CE0;   // 0x0000000141996CE0
extern _RTL_SRWLOCK g_0000000141996CE8;          // 0x0000000141996CE8

// 0x00000001405DB530
void sub_00000001405DB530(void* pEntry)
{
	AcquireSRWLockExclusive(&g_0000000141996CE8);
	sub_0000000140B437E0(g_0000000141996CE0, pEntry);
	ReleaseSRWLockExclusive(&g_0000000141996CE8);
}
