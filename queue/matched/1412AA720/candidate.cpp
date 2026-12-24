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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callable_1412AA720
{
    virtual void Destroy(bool bFree) = 0;
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1412AA720
{
    unsigned long long nWord;
    unsigned long long aCapture[4];

    void Reset()
    {
        Callable_1412AA720* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1412AA720*)(nWord & ~1ull) : (Callable_1412AA720*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    ~Function_1412AA720() { Reset(); }
};

struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

extern const char g_000000014170B230[];   // 0x000000014170B230
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern const char g_000000014170B138[];   // 0x000000014170B138
extern char g_0000000141717598[];   // 0x0000000141717598

struct String_1412A96E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage

    ~String_1412A96E0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Array_1406D70E0
{
    char aData[0x18];
    Array_1406D70E0::~Array_1406D70E0();   // 0x00000001406D70E0
};

struct Base_1412A96E0
{
    const void* pVtbl;
    ~Base_1412A96E0() { pVtbl = g_000000014167F0C8; }
};

struct Object_1412A96E0 : Base_1412A96E0
{
    String_1412A96E0 tName;         // 0x08
    char aUnk20[0x18];              // 0x20
    Array_1406D70E0 tMember;        // 0x38
    ~Object_1412A96E0() { pVtbl = g_000000014170B230; }
};

struct EntryList_1412AA720
{
    char aArray[0x18];              // 0x00  an Array_14005CC40
    ~EntryList_1412AA720() { sub_000000014005CC40((Array_14005CC40*)aArray); }
};

struct Cursor_1412AA720
{
    void* pCurrent;
    ~Cursor_1412AA720() { pCurrent = nullptr; }
};

struct Owner_1412AA720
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

struct Service_1412AA720
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Release(void* pHandle);   // 0x20
};

struct Registry_1412AA720
{
    void* pUnk00;
    _RTL_SRWLOCK tLock;             // 0x08
    Function_1412AA720 tCallback;   // 0x10
};
extern Registry_1412AA720* g_0000000141DCE1D0;   // 0x0000000141DCE1D0
extern volatile long g_0000000141E78CFC;   // 0x0000000141E78CFC

struct Base_1412AA720
{
    const void* pVtbl;              // 0x00
    int nId;                        // 0x08
    Owner_1412AA720* pOwner;        // 0x10
    ~Base_1412AA720()
    {
        pVtbl = g_0000000141717598;
        pOwner->Unregister(nId);
    }
};

struct Object_1412AA720 : Base_1412AA720
{
    void* pUnk18;                   // 0x18
    Service_1412AA720* pService;    // 0x20
    Function_1412AA720 tCallback;   // 0x28
    void* pHandle;                  // 0x50
    void* pUnk58;                   // 0x58
    EntryList_1412AA720 tEntries;   // 0x60
    void* pUnk78;                   // 0x78
    Cursor_1412AA720 tCursor;       // 0x80
    Object_1412A96E0 tName;         // 0x88

    ~Object_1412AA720()
    {
        pVtbl = g_000000014170B138;
        if (_InterlockedExchangeAdd(&g_0000000141E78CFC, -1) == 1)
        {
            pService->Release(pHandle);
            Registry_1412AA720* pRegistry = g_0000000141DCE1D0;
            AcquireSRWLockExclusive(&pRegistry->tLock);
            pRegistry->tCallback.Reset();
            ReleaseSRWLockExclusive(&pRegistry->tLock);
        }
    }
};

// Scalar deleting destructor (compiler-made in the original): the last instance also releases its handle and clears
// the shared callback; then the members and the base, and frees the object when bit 0 is set.
// 0x00000001412AA720
Object_1412AA720* sub_00000001412AA720(Object_1412AA720* pObject, unsigned int nFlags)
{
    pObject->~Object_1412AA720();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
