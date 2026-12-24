#include <new>
using U64 = unsigned long long;

struct _RTL_SRW141D63F40 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141D63F40* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141D63F40* pLock);

struct RBTree_1410C3780
{
    RBTree_1410C3780* pNext;
    RBTree_1410C3780* pFirst;
    RBTree_1410C3780* pLast;
};
struct sub_0000000140044D20_LockedList
{
    _RTL_SRW141D63F40 lock;
    RBTree_1410C3780 head;
    bool bFlag;
    void* pUnknown28;
};
extern sub_0000000140044D20_LockedList g_0000000141D63F40;   // 0x0000000141D63F40
extern char g_0000000141D63F48[];   // 0x0000000141D63F48
// iblis: differs only its address is used here, as the head node that the find and the insert compare with
// The tree head, seen here under its own symbol: the find and the insert compare against it, the lock is the list's.

struct sub_0000000140938640Strc;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// An array that keeps up to 16 items in itself; a negative capacity means the storage is not owned.
struct Array_14094B0B0
{
    U64* pData;                             // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    U64 aStorage[16];                       // 0x18

    // The items are left as they are: the temporary below is zeroed as a whole first.
    __forceinline Array_14094B0B0()
    {
        nSize = 0;
        pData = aStorage;
        nCapacity = (long long)0x8000000000000010ull;
    }
};
struct OwnArray_14094B0B0 : Array_14094B0B0
{
    __forceinline ~OwnArray_14094B0B0()
    {
        nSize = 0;
        if (nCapacity >= 0)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

extern const char g_00000001416743D0[];   // 0x00000001416743D0

struct Listener_14094B0B0;

// What the map holds for a key: the open object, its two texts, and how many use it.
struct Object_140940820
{
    const void* pVtbl;                      // 0x000
    sub_0000000140938640Strc* pOwner;       // 0x008
    Array_14094B0B0 tFirst;                  // 0x010
    Array_14094B0B0 tSecond;                 // 0x0A8
    int n140;                               // 0x140

    // The derived object's table at once: the original's store of this class's own table is gone.
    __forceinline Object_140940820() : pOwner(nullptr), n140(0) { pVtbl = g_00000001416743D0; }
};
struct Object_140942010 : Object_140940820
{
    ~Object_140942010();   // 0x0000000140942010
};
// The same with one more array, which its destructor empties first.
struct Value_14094B0B0 : Object_140942010
{
    U64 n148;                               // 0x148
    OwnArray_14094B0B0 t150;            // 0x150

    ~Value_14094B0B0()
    {
        pVtbl = g_00000001416743D0;
    }
};
struct IObject_14094B0B0
{
    virtual void Slot0();
    virtual void Open(Listener_14094B0B0* pListener);   // vtable + 0x08
};

struct MapNode_14094E570
{
    MapNode_14094E570* pParent;             // 0x00
    MapNode_14094E570* pLeft;               // 0x08
    MapNode_14094E570* pRight;              // 0x10
    bool bBlack;                            // 0x18
    U64 nKey;                               // 0x20
    Value_14094B0B0 tValue;                 // 0x28
};
struct Map_14094E570;
struct InsertResult_14094E570
{
    MapNode_14094E570* pNode;               // 0x00
    bool bInserted;                         // 0x08
};
InsertResult_14094E570* sub_000000014094E570(Map_14094E570* pMap, InsertResult_14094E570* pResult, const U64* pKey, const Value_14094B0B0* pValue);   // 0x000000014094E570
// iblis: differs the same object, seen through the types this unit names
void sub_000000014094E330(void* pOwner, unsigned long long nKey);   // 0x000000014094E330

struct Listener_14094B0B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual U64 GetKey();                   // vtable + 0x20
    char unk0x08[0x1C0 - 0x08];
    Object_140942010* pObject;              // 0x1C0
};

struct Iterator_14094B0B0 { MapNode_14094E570* pNode; };
inline Iterator_14094B0B0 Find_14094B0B0(U64 nKey)
{
    MapNode_14094E570* pHead = (MapNode_14094E570*)g_0000000141D63F48;
    MapNode_14094E570* pResult = pHead;
    MapNode_14094E570* pNode = pHead->pParent;
    while (pNode)
    {
        if (!(pNode->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    Iterator_14094B0B0 it;
    if (pResult == pHead || nKey < pResult->nKey)
        it.pNode = pHead;
    else
        it.pNode = pResult;
    return it;
}

// Takes the shared object for the listener's key, opening it when it is the first to ask, after letting go of the one it had.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x000000014094B0B0
bool sub_000000014094B0B0(Listener_14094B0B0* pThis, U64 nOldKey)
{
    ParamHold<U64> t_nOldKey(nOldKey);
    if (pThis->pObject)
        sub_000000014094E330(pThis, t_nOldKey.v);
    AcquireSRWLockExclusive(&g_0000000141D63F40.lock);
    U64 nKey = pThis->GetKey();
    InsertResult_14094E570 tResult;
    sub_000000014094E570((Map_14094E570*)g_0000000141D63F48, &tResult, &nKey, &Value_14094B0B0());
    Object_140942010* pObject;
    if (tResult.bInserted)
    {
        pObject = &tResult.pNode->tValue;
        ((IObject_14094B0B0*)pObject)->Open(pThis);
    }
    else
        pObject = &Find_14094B0B0(nKey).pNode->tValue;
    ++pObject->n140;
    ReleaseSRWLockExclusive(&g_0000000141D63F40.lock);
    pThis->pObject = pObject;
    return true;
}
