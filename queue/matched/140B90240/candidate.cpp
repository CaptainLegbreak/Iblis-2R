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

struct Node_140B90500;
struct Head_140B90500;
Node_140B90500* sub_0000000140B90500(Head_140B90500* pHead);   // 0x0000000140B90500
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs frees the block it is given, as the verified free helper at 0x140A76ED0 declares it; this caller passes the block
extern char g_000000014169E950[];   // 0x000000014169E950
extern const char g_000000014164FF38[];   // 0x000000014164FF38

struct Pool140B90240
{
    void** pVtbl;               // 0x00
    char unk0x08[0x18];
    char aQueue[0x10];          // 0x20
    CRITICAL_SECTION cs;        // 0x30
};

// 0x0000000140B90240
void sub_0000000140B90240(Pool140B90240* pThis)
{
    pThis->pVtbl = (void**)g_000000014169E950;
    void* pEntry;
    while ((pEntry = ((void*)sub_0000000140B90500((Head_140B90500*)pThis->aQueue))) != 0)
        sub_00000001414E8158(((void**)pEntry)[-1]);
    DeleteCriticalSection(&pThis->cs);
    pThis->pVtbl = (void**)((char*)g_000000014164FF38);
}
