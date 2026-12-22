#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_1413311C0
{
    virtual void Destroy(bool bFree) = 0;
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1413311C0
{
    unsigned long long nWord;
    unsigned long long aCapture[4];

    void Reset()
    {
        Callable_1413311C0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1413311C0*)(nWord & ~1ull) : (Callable_1413311C0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    ~Function_1413311C0() { Reset(); }
};

struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

extern const char g_00000001417F87F0[];   // 0x00000001417F87F0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern const char g_00000001417F86E0[];   // 0x00000001417F86E0
extern const char g_00000001418044C8[];   // 0x00000001418044C8

struct String_14132FC90
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_14132FC90()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Array_140746DE0
{
    char aData[0x18];
    Array_140746DE0::~Array_140746DE0();   // 0x0000000140746DE0
};

struct Base_14132FC90
{
    const void* pVtbl;
    ~Base_14132FC90() { pVtbl = g_000000014176C5F0; }
};

struct Object_14132FC90 : Base_14132FC90
{
    String_14132FC90 tName;         // 0x08
    char aUnk20[0x18];              // 0x20
    Array_140746DE0 tMember;        // 0x38
    ~Object_14132FC90() { pVtbl = g_00000001417F87F0; }
};

struct EntryList_1413311C0
{
    char aArray[0x18];              // 0x00  an Array_14005CC30
    ~EntryList_1413311C0() { sub_000000014005CC30((Array_14005CC30*)aArray); }
};

struct Cursor_1413311C0
{
    void* pCurrent;
    ~Cursor_1413311C0() { pCurrent = nullptr; }
};

struct Owner_1413311C0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Unregister(int nId);   // 0x40
};

struct Service_1413311C0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Release(void* pHandle);   // 0x20
};

struct Registry_1413311C0
{
    void* pUnk00;
    _RTL_SRWLOCK tLock;             // 0x08
    Function_1413311C0 tCallback;   // 0x10
};
extern Registry_1413311C0* g_0000000141EBD5A0;   // 0x0000000141EBD5A0
extern volatile long g_0000000141F67F6C;   // 0x0000000141F67F6C

struct Base_1413311C0
{
    const void* pVtbl;              // 0x00
    int nId;                        // 0x08
    Owner_1413311C0* pOwner;        // 0x10
    ~Base_1413311C0()
    {
        pVtbl = g_00000001418044C8;
        pOwner->Unregister(nId);
    }
};

struct Object_1413311C0 : Base_1413311C0
{
    void* pUnk18;                   // 0x18
    Service_1413311C0* pService;    // 0x20
    Function_1413311C0 tCallback;   // 0x28
    void* pHandle;                  // 0x50
    void* pUnk58;                   // 0x58
    EntryList_1413311C0 tEntries;   // 0x60
    void* pUnk78;                   // 0x78
    Cursor_1413311C0 tCursor;       // 0x80
    Object_14132FC90 tName;         // 0x88

    ~Object_1413311C0()
    {
        pVtbl = g_00000001417F86E0;
        if (_InterlockedExchangeAdd(&g_0000000141F67F6C, -1) == 1)
        {
            pService->Release(pHandle);
            Registry_1413311C0* pRegistry = g_0000000141EBD5A0;
            AcquireSRWLockExclusive(&pRegistry->tLock);
            pRegistry->tCallback.Reset();
            ReleaseSRWLockExclusive(&pRegistry->tLock);
        }
    }
};

// Scalar deleting destructor (compiler-made in the original): the last instance also releases its handle and clears
// the shared callback; then the members and the base, and frees the object when bit 0 is set.
// 0x00000001413311C0
Object_1413311C0* sub_00000001413311C0(Object_1413311C0* pObject, unsigned int nFlags)
{
    pObject->~Object_1413311C0();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
