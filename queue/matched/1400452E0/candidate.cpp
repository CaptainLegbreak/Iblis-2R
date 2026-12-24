extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct sub_00000001400452E0_Link
{
    sub_00000001400452E0_Link* pNext;
    sub_00000001400452E0_Link* pFirst;
    sub_00000001400452E0_Link* pLast;
};

// A lock with an empty list (its first and last point back at the list head) and two cleared fields.
struct sub_00000001400452E0_LockedList
{
    _RTL_SRWLOCK lock;
    sub_00000001400452E0_Link head;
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

extern sub_00000001400452E0_LockedList g_0000000141D640A8; // 0x0000000141D640A8
void sub_000000014152F830(); // 0x000000014152F830

// 0x00000001400452E0
int sub_00000001400452E0()
{
    g_0000000141D640A8.Init();
    return atexit(sub_000000014152F830);
}
