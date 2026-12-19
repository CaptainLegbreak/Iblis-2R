typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pLock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pLock);

// Storage of 0x28 bytes: holds the object itself, or a pointer to it on the heap with the low bit set.
struct Storage_1400781C0
{
    unsigned long long aWords[5];
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

// The object held in a callable's storage.
class Callable_1414DEE00
{
public:
    virtual void Destroy(bool bFree);
};

struct Map_1414DEE00
{
    char _unk0x00[8];
};

Storage_1400781C0* sub_00000001414DF660(Map_1414DEE00* pMap, unsigned long long* pKey);   // 0x00000001414DF660

// Callbacks stored under increasing ids.
struct Registry_1414DEE00
{
    void* pVtbl;                    // 0x00
    CRITICAL_SECTION tLock;         // 0x08
    unsigned long long nNextId;     // 0x30
    Map_1414DEE00 tCallbacks;       // 0x38
};

// Stores a copy of the callable under the next id and returns that id.
// 0x00000001414DEE00
unsigned long long sub_00000001414DEE00(Registry_1414DEE00* pRegistry, Storage_1400781C0* pCallable)
{
    EnterCriticalSection(&pRegistry->tLock);
    Storage_1400781C0* pSlot = sub_00000001414DF660(&pRegistry->tCallbacks, &pRegistry->nNextId);
    if (pCallable != pSlot)
    {
        Callable_1414DEE00* pTarget = (*(unsigned char*)pSlot & 1)
            ? (Callable_1414DEE00*)(pSlot->aWords[0] & ~1ULL)
            : (Callable_1414DEE00*)pSlot;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)pSlot);
        }
        sub_00000001400781C0(pSlot, pCallable);
    }
    unsigned long long nId = pRegistry->nNextId++;
    LeaveCriticalSection(&pRegistry->tLock);
    return nId;
}
