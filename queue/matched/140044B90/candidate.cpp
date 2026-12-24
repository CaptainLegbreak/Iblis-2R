extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct sub_0000000140044B90_Link
{
    sub_0000000140044B90_Link* pNext;
    sub_0000000140044B90_Link* pFirst;
    sub_0000000140044B90_Link* pLast;
};

// A lock with an empty list (its first and last point back at the list head) and two cleared fields.
struct sub_0000000140044B90_LockedList
{
    _RTL_SRWLOCK lock;
    sub_0000000140044B90_Link head;
    bool bFlag;
    void* pUnknown28;

    void Init()
    {
        InitializeSRWLock(&lock);
        head.pNext = nullptr;
        head.pFirst = &head;
        head.pLast = &head;
        bFlag = false;
        pUnknown28 = nullptr;
    }
};

extern sub_0000000140044B90_LockedList g_0000000141D63EE0; // 0x0000000141D63EE0
void sub_000000014152F3B0(); // 0x000000014152F3B0

// 0x0000000140044B90
int sub_0000000140044B90()
{
    g_0000000141D63EE0.Init();
    return atexit(sub_000000014152F3B0);
}
