#include <new>
using U64 = unsigned long long;

struct _RTL_SRW141D640A8 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141D640A8* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141D640A8* pLock);

struct RBTree_1410C3780
{
    RBTree_1410C3780* pNext;
    RBTree_1410C3780* pFirst;
    RBTree_1410C3780* pLast;
};
struct sub_00000001400452E0_LockedList
{
    _RTL_SRW141D640A8 lock;
    RBTree_1410C3780 head;
    bool bFlag;
    void* pUnknown28;
};
extern sub_00000001400452E0_LockedList g_0000000141D640A8;   // 0x0000000141D640A8
extern char g_0000000141D640B0[];   // 0x0000000141D640B0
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
struct Array_14095B050
{
    U64* pData;                             // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    U64 aStorage[16];                       // 0x18

    // The items are left as they are: the temporary below is zeroed as a whole first.
    __forceinline Array_14095B050()
    {
        nSize = 0;
        pData = aStorage;
        nCapacity = (long long)0x8000000000000010ull;
    }
};
struct OwnArray_14095B050 : Array_14095B050
{
    __forceinline ~OwnArray_14095B050()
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

extern const char g_0000000141674810[];   // 0x0000000141674810

struct Listener_14095B050;

// What the map holds for a key: the open object, its two texts, and how many use it.
struct Object_140940820
{
    const void* pVtbl;                      // 0x000
    sub_0000000140938640Strc* pOwner;       // 0x008
    Array_14095B050 tFirst;                  // 0x010
    Array_14095B050 tSecond;                 // 0x0A8
    int n140;                               // 0x140

    // The derived object's table at once: the original's store of this class's own table is gone.
    __forceinline Object_140940820() : pOwner(nullptr), n140(0) { pVtbl = g_0000000141674810; }
};
struct Object_140942010 : Object_140940820
{
    ~Object_140942010();   // 0x0000000140942010
};
// The same with one more array, which its destructor empties first.
struct Value_14095B050 : Object_140942010
{
    OwnArray_14095B050 t148;            // 0x148

    ~Value_14095B050()
    {
        pVtbl = g_0000000141674810;
    }
};
struct IObject_14095B050
{
    virtual void Slot0();
    virtual void Open(Listener_14095B050* pListener);   // vtable + 0x08
};

struct MapNode_14095C540
{
    MapNode_14095C540* pParent;             // 0x00
    MapNode_14095C540* pLeft;               // 0x08
    MapNode_14095C540* pRight;              // 0x10
    bool bBlack;                            // 0x18
    U64 nKey;                               // 0x20
    Value_14095B050 tValue;                 // 0x28
};
struct Map_14095C540;
struct InsertResult_14095C540
{
    MapNode_14095C540* pNode;               // 0x00
    bool bInserted;                         // 0x08
};
InsertResult_14095C540* sub_000000014095C540(Map_14095C540* pMap, InsertResult_14095C540* pResult, const U64* pKey, const Value_14095B050* pValue);   // 0x000000014095C540
// iblis: differs the same object, seen through the types this unit names
void sub_000000014095C300(void* pOwner, unsigned long long nKey);   // 0x000000014095C300

struct Listener_14095B050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual U64 GetKey();                   // vtable + 0x20
    char unk0x08[0x150 - 0x08];
    Object_140942010* pObject;              // 0x150
};

struct Iterator_14095B050 { MapNode_14095C540* pNode; };
inline Iterator_14095B050 Find_14095B050(U64 nKey)
{
    MapNode_14095C540* pHead = (MapNode_14095C540*)g_0000000141D640B0;
    MapNode_14095C540* pResult = pHead;
    MapNode_14095C540* pNode = pHead->pParent;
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
    Iterator_14095B050 it;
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

// 0x000000014095B050
bool sub_000000014095B050(Listener_14095B050* pThis, U64 nOldKey)
{
    ParamHold<U64> t_nOldKey(nOldKey);
    if (pThis->pObject)
        sub_000000014095C300(pThis, t_nOldKey.v);
    AcquireSRWLockExclusive(&g_0000000141D640A8.lock);
    U64 nKey = pThis->GetKey();
    InsertResult_14095C540 tResult;
    sub_000000014095C540((Map_14095C540*)g_0000000141D640B0, &tResult, &nKey, &Value_14095B050());
    Object_140942010* pObject;
    if (tResult.bInserted)
    {
        pObject = &tResult.pNode->tValue;
        ((IObject_14095B050*)pObject)->Open(pThis);
    }
    else
        pObject = &Find_14095B050(nKey).pNode->tValue;
    ++pObject->n140;
    ReleaseSRWLockExclusive(&g_0000000141D640A8.lock);
    pThis->pObject = pObject;
    return true;
}
