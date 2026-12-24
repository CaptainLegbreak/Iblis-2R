union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// A registry guarded by a lock at its start; the table follows at 0x08.
struct LockedQueue_0000000140C064C0
{
    _RTL_SRWLOCK tLock;   // 0x00
    char aTable[0x40];    // 0x08
};
LockedQueue_0000000140C064C0* sub_0000000140C064C0();   // 0x0000000140C064C0
struct Element_0000000140089E70;
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

extern void* g_00000001416A5730[];   // 0x00000001416A5730

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140C06840
{
    virtual void Destroy(unsigned int nFlags);
};

__forceinline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_140C06840* pHeld = pTagged->bHeap ? (Held_140C06840*)(pTagged->nValue & ~1ull) : (Held_140C06840*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

// The handler stored in the table: an inline object whose vtable is the default handler's.
struct Handler_140C06840
{
    Tagged14005F1C0 tTagged;
    char aPad08[0x20];
};

// Under the registry lock, adds an entry set to 1 holding the default handler.
// 0x0000000140C06840
void sub_0000000140C06840()
{
    LockedQueue_0000000140C064C0* pRegistry = sub_0000000140C064C0();
    AcquireSRWLockExclusive(&pRegistry->tLock);
    LockedQueue_0000000140C064C0* pTable = sub_0000000140C064C0();
    Handler_140C06840 tHandler;
    tHandler.tTagged.nValue = (unsigned long long)&g_00000001416A5730;
    unsigned long long* pEntry = ((unsigned long long*)sub_0000000140089FD0((Deque_0000000140089E70*)pTable->aTable));
    *pEntry = 1;
    sub_000000014007FF80(pEntry, &tHandler.tTagged.nValue);
    DestroyHeld(&tHandler.tTagged);
    ReleaseSRWLockExclusive(&pRegistry->tLock);
}
