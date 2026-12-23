struct _RTL_SRWLOCK
{
	void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Control_140BBD210;

void sub_0000000140BBDAF0(Control_140BBD210* pControl, void* p);   // 0x0000000140BBDAF0

extern Control_140BBD210* g_0000000141A85EE0;   // 0x0000000141A85EE0
extern _RTL_SRWLOCK g_0000000141A85EE8;          // 0x0000000141A85EE8

// 0x000000014064ACE0
void sub_000000014064ACE0(void* pEntry)
{
	AcquireSRWLockExclusive(&g_0000000141A85EE8);
	sub_0000000140BBDAF0(g_0000000141A85EE0, pEntry);
	ReleaseSRWLockExclusive(&g_0000000141A85EE8);
}
