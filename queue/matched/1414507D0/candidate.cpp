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
struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

// The object held in a callable's storage.
class Callable_1414507D0
{
public:
    virtual void Destroy(bool bFree);
};

struct Map_1414507D0
{
    char _unk0x00[8];
};

Storage_14006E5A0* sub_0000000141451030(Map_1414507D0* pMap, unsigned long long* pKey);   // 0x0000000141451030

// Callbacks stored under increasing ids.
struct Registry_1414507D0
{
    void* pVtbl;                    // 0x00
    CRITICAL_SECTION tLock;         // 0x08
    unsigned long long nNextId;     // 0x30
    Map_1414507D0 tCallbacks;       // 0x38
};

// Stores a copy of the callable under the next id and returns that id.
// 0x00000001414507D0
unsigned long long sub_00000001414507D0(Registry_1414507D0* pRegistry, Storage_14006E5A0* pCallable)
{
    EnterCriticalSection(&pRegistry->tLock);
    Storage_14006E5A0* pSlot = sub_0000000141451030(&pRegistry->tCallbacks, &pRegistry->nNextId);
    if (pCallable != pSlot)
    {
        Callable_1414507D0* pTarget = (*(unsigned char*)pSlot & 1)
            ? (Callable_1414507D0*)(pSlot->aWords[0] & ~1ULL)
            : (Callable_1414507D0*)pSlot;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)pSlot);
        }
        sub_000000014006E5A0(pSlot, pCallable);
    }
    unsigned long long nId = pRegistry->nNextId++;
    LeaveCriticalSection(&pRegistry->tLock);
    return nId;
}
