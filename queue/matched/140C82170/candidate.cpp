union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// A registry guarded by a lock at its start; the table follows at 0x08.
struct LockedQueue_0000000140C81DF0
{
    _RTL_SRWLOCK tLock;   // 0x00
    char aTable[0x40];    // 0x08
};
LockedQueue_0000000140C81DF0* sub_0000000140C81DF0();   // 0x0000000140C81DF0
struct Element_000000014009A570;
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

extern void* g_0000000141792D00[];   // 0x0000000141792D00

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140C82170
{
    virtual void Destroy(unsigned int nFlags);
};

__forceinline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_140C82170* pHeld = pTagged->bHeap ? (Held_140C82170*)(pTagged->nValue & ~1ull) : (Held_140C82170*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

// The handler stored in the table: an inline object whose vtable is the default handler's.
struct Handler_140C82170
{
    Tagged14005F1C0 tTagged;
    char aPad08[0x20];
};

// Under the registry lock, adds an entry set to 1 holding the default handler.
// 0x0000000140C82170
void sub_0000000140C82170()
{
    LockedQueue_0000000140C81DF0* pRegistry = sub_0000000140C81DF0();
    AcquireSRWLockExclusive(&pRegistry->tLock);
    LockedQueue_0000000140C81DF0* pTable = sub_0000000140C81DF0();
    Handler_140C82170 tHandler;
    tHandler.tTagged.nValue = (unsigned long long)&g_0000000141792D00;
    unsigned long long* pEntry = ((unsigned long long*)sub_000000014009A6D0((Deque_000000014009A570*)pTable->aTable));
    *pEntry = 1;
    sub_000000014008F8C0(pEntry, &tHandler.tTagged.nValue);
    DestroyHeld(&tHandler.tTagged);
    ReleaseSRWLockExclusive(&pRegistry->tLock);
}
