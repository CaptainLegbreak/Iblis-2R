#include <new>
using U64 = unsigned long long;

struct _RTL_SRW141E53128 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141E53128* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141E53128* pLock);

struct RBTree_141147DC0
{
    RBTree_141147DC0* pNext;
    RBTree_141147DC0* pFirst;
    RBTree_141147DC0* pLast;
};
struct sub_0000000140044A80_LockedList
{
    _RTL_SRW141E53128 lock;
    RBTree_141147DC0 head;
    bool bFlag;
    void* pUnknown28;
};
extern sub_0000000140044A80_LockedList g_0000000141E53128;   // 0x0000000141E53128
extern char g_0000000141E53130[];   // 0x0000000141E53130
// The tree head, seen here under its own symbol: the find and the insert compare against it, the lock is the list's.

struct sub_00000001409AB290Strc;

// An array that keeps up to 16 items in itself; a negative capacity means the storage is not owned.
struct Array_1409B0960
{
    U64* pData;                             // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    U64 aStorage[16];                       // 0x18

    // The items are left as they are: the temporary below is zeroed as a whole first.
    __forceinline Array_1409B0960()
    {
        nSize = 0;
        pData = aStorage;
        nCapacity = (long long)0x8000000000000010ull;
    }
};

extern const char g_0000000141761028[];   // 0x0000000141761028

struct Listener_1409B0960;

// What the map holds for a key: the open object, its two texts, and how many use it.
struct Object_1409B3470
{
    const void* pVtbl;                      // 0x000
    sub_00000001409AB290Strc* pOwner;       // 0x008
    Array_1409B0960 tFirst;                  // 0x010
    Array_1409B0960 tSecond;                 // 0x0A8
    int n140;                               // 0x140

    // The derived object's table at once: the original's store of this class's own table is gone.
    __forceinline Object_1409B3470() : pOwner(nullptr), n140(0) { pVtbl = g_0000000141761028; }
};
struct Object_1409B4C60 : Object_1409B3470
{
    U64 n148;                               // 0x148

    ~Object_1409B4C60();   // 0x00000001409B4C60
};
struct IObject_1409B0960
{
    virtual void Slot0();
    virtual void Open(Listener_1409B0960* pListener);   // vtable + 0x08
};

struct MapNode_1409B2EE0
{
    MapNode_1409B2EE0* pParent;             // 0x00
    MapNode_1409B2EE0* pLeft;               // 0x08
    MapNode_1409B2EE0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    U64 nKey;                               // 0x20
    Object_1409B4C60 tValue;                // 0x28
};
struct Map_1409B2EE0;
struct InsertResult_1409B2EE0
{
    MapNode_1409B2EE0* pNode;               // 0x00
    bool bInserted;                         // 0x08
};
InsertResult_1409B2EE0* sub_00000001409B2EE0(Map_1409B2EE0* pMap, InsertResult_1409B2EE0* pResult, const U64* pKey, const Object_1409B4C60* pValue);   // 0x00000001409B2EE0
void sub_00000001409B27B0(void* pOwner, unsigned long long nKey);   // 0x00000001409B27B0

struct Listener_1409B0960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual U64 GetKey();                   // vtable + 0x20
    char unk0x08[0x1A8 - 0x08];
    Object_1409B4C60* pObject;              // 0x1A8
};

struct Iterator_1409B0960 { MapNode_1409B2EE0* pNode; };
inline Iterator_1409B0960 Find_1409B0960(U64 nKey)
{
    MapNode_1409B2EE0* pHead = (MapNode_1409B2EE0*)g_0000000141E53130;
    MapNode_1409B2EE0* pResult = pHead;
    MapNode_1409B2EE0* pNode = pHead->pParent;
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
    Iterator_1409B0960 it;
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

// 0x00000001409B0960
bool sub_00000001409B0960(Listener_1409B0960* pThis, U64 nOldKey)
{
    ParamHold<U64> t_nOldKey(nOldKey);
    if (pThis->pObject)
        sub_00000001409B27B0(pThis, t_nOldKey.v);
    AcquireSRWLockExclusive(&g_0000000141E53128.lock);
    U64 nKey = pThis->GetKey();
    InsertResult_1409B2EE0 tResult;
    sub_00000001409B2EE0((Map_1409B2EE0*)g_0000000141E53130, &tResult, &nKey, &Object_1409B4C60());
    Object_1409B4C60* pObject;
    if (tResult.bInserted)
    {
        pObject = &tResult.pNode->tValue;
        ((IObject_1409B0960*)pObject)->Open(pThis);
    }
    else
        pObject = &Find_1409B0960(nKey).pNode->tValue;
    ++pObject->n140;
    ReleaseSRWLockExclusive(&g_0000000141E53128.lock);
    pThis->pObject = pObject;
    return true;
}
