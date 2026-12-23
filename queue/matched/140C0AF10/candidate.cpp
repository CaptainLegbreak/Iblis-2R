// Destructor: frees every queued block (its allocation starts 8 bytes before the entry), deletes the lock, then the base vtable.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Node_140C0B1D0;
struct Head_140C0B1D0;
Node_140C0B1D0* sub_0000000140C0B1D0(Head_140C0B1D0* pHead);   // 0x0000000140C0B1D0
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the block
extern char g_000000014178BED0[];   // 0x000000014178BED0
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

struct Pool140C0AF10
{
    void** pVtbl;               // 0x00
    char unk0x08[0x18];
    char aQueue[0x10];          // 0x20
    CRITICAL_SECTION cs;        // 0x30
};

// 0x0000000140C0AF10
void sub_0000000140C0AF10(Pool140C0AF10* pThis)
{
    pThis->pVtbl = (void**)g_000000014178BED0;
    void* pEntry;
    while ((pEntry = ((void*)sub_0000000140C0B1D0((Head_140C0B1D0*)pThis->aQueue))) != 0)
        sub_000000014157AA04(((void**)pEntry)[-1]);
    DeleteCriticalSection(&pThis->cs);
    pThis->pVtbl = (void**)((char*)g_000000014173CBA8);
}
