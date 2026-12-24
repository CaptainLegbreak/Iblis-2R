#include <new>
using U64 = unsigned long long;

struct _RTL_SRW141FA2648 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141FA2648* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141FA2648* pLock);

struct RBTree_1410C3780
{
    RBTree_1410C3780* pNext;
    RBTree_1410C3780* pFirst;
    RBTree_1410C3780* pLast;
};
struct sub_0000000140041540_LockedList
{
    _RTL_SRW141FA2648 lock;
    RBTree_1410C3780 head;
    bool bFlag;
    void* pUnknown28;
};
extern sub_0000000140041540_LockedList g_0000000141FA2648;   // 0x0000000141FA2648
extern char g_0000000141FA2650[];   // 0x0000000141FA2650
// The tree head, seen here under its own symbol: the find and the insert compare against it, the lock is the list's.

struct sub_0000000140938640Strc;

// An array that keeps up to 16 items in itself; a negative capacity means the storage is not owned.
struct Array_140961590
{
    U64* pData;                             // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    U64 aStorage[16];                       // 0x18

    // The items are left as they are: the temporary below is zeroed as a whole first.
    __forceinline Array_140961590()
    {
        nSize = 0;
        pData = aStorage;
        nCapacity = (long long)0x8000000000000010ull;
    }
};

extern const char g_00000001416756F8[];   // 0x00000001416756F8

struct Listener_140961590;

// What the map holds for a key: the open object, its two texts, and how many use it.
struct Object_140940820
{
    const void* pVtbl;                      // 0x000
    sub_0000000140938640Strc* pOwner;       // 0x008
    Array_140961590 tFirst;                  // 0x010
    Array_140961590 tSecond;                 // 0x0A8
    int n140;                               // 0x140

    // The derived object's table at once: the original's store of this class's own table is gone.
    __forceinline Object_140940820() : pOwner(nullptr), n140(0) { pVtbl = g_00000001416756F8; }
};
struct Object_140942010 : Object_140940820
{
    U64 n148;                               // 0x148

    ~Object_140942010();   // 0x0000000140942010
};
struct IObject_140961590
{
    virtual void Slot0();
    virtual void Open(Listener_140961590* pListener);   // vtable + 0x08
};

struct MapNode_140962530
{
    MapNode_140962530* pParent;             // 0x00
    MapNode_140962530* pLeft;               // 0x08
    MapNode_140962530* pRight;              // 0x10
    bool bBlack;                            // 0x18
    U64 nKey;                               // 0x20
    Object_140942010 tValue;                // 0x28
};
struct Map_140962530;
struct InsertResult_140962530
{
    MapNode_140962530* pNode;               // 0x00
    bool bInserted;                         // 0x08
};
InsertResult_140962530* sub_0000000140962530(Map_140962530* pMap, InsertResult_140962530* pResult, const U64* pKey, const Object_140942010* pValue);   // 0x0000000140962530
void sub_00000001409624A0(void* pOwner, unsigned long long nKey);   // 0x00000001409624A0

struct Listener_140961590
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual U64 GetKey();                   // vtable + 0x20
    char unk0x08[0x140 - 0x08];
    Object_140942010* pObject;              // 0x140
};

struct Iterator_140961590 { MapNode_140962530* pNode; };
inline Iterator_140961590 Find_140961590(U64 nKey)
{
    MapNode_140962530* pHead = (MapNode_140962530*)g_0000000141FA2650;
    MapNode_140962530* pResult = pHead;
    MapNode_140962530* pNode = pHead->pParent;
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
    Iterator_140961590 it;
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

// 0x0000000140961590
bool sub_0000000140961590(Listener_140961590* pThis, U64 nOldKey)
{
    ParamHold<U64> t_nOldKey(nOldKey);
    if (pThis->pObject)
        sub_00000001409624A0(pThis, t_nOldKey.v);
    AcquireSRWLockExclusive(&g_0000000141FA2648.lock);
    U64 nKey = pThis->GetKey();
    InsertResult_140962530 tResult;
    sub_0000000140962530((Map_140962530*)g_0000000141FA2650, &tResult, &nKey, &Object_140942010());
    Object_140942010* pObject;
    if (tResult.bInserted)
    {
        pObject = &tResult.pNode->tValue;
        ((IObject_140961590*)pObject)->Open(pThis);
    }
    else
        pObject = &Find_140961590(nKey).pNode->tValue;
    ++pObject->n140;
    ReleaseSRWLockExclusive(&g_0000000141FA2648.lock);
    pThis->pObject = pObject;
    return true;
}
