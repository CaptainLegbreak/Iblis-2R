extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct sub_0000000140044C40_Link
{
    sub_0000000140044C40_Link* pNext;
    sub_0000000140044C40_Link* pFirst;
    sub_0000000140044C40_Link* pLast;
};

// A lock with an empty list (its first and last point back at the list head) and two cleared fields.
struct sub_0000000140044C40_LockedList
{
    _RTL_SRWLOCK lock;
    sub_0000000140044C40_Link head;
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

extern sub_0000000140044C40_LockedList g_0000000141E53190; // 0x0000000141E53190
void sub_00000001415BDB50(); // 0x00000001415BDB50

// 0x0000000140044C40
int sub_0000000140044C40()
{
    g_0000000141E53190.Init();
    return atexit(sub_00000001415BDB50);
}
