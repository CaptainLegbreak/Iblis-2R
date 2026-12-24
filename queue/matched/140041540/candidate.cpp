extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct sub_0000000140041540_Link
{
    sub_0000000140041540_Link* pNext;
    sub_0000000140041540_Link* pFirst;
    sub_0000000140041540_Link* pLast;
};

// A lock with an empty list (its first and last point back at the list head) and two cleared fields.
struct sub_0000000140041540_LockedList
{
    _RTL_SRWLOCK lock;
    sub_0000000140041540_Link head;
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

extern sub_0000000140041540_LockedList g_0000000141FA2648; // 0x0000000141FA2648
void sub_000000014152D770(); // 0x000000014152D770

// 0x0000000140041540
int sub_0000000140041540()
{
    g_0000000141FA2648.Init();
    return atexit(sub_000000014152D770);
}
