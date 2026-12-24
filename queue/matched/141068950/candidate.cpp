// Removes one id's entry from a lock-guarded id map: under the owner's critical section, find the id's node, destroy
// the callback held in it, free the node and unlink it.
using Size = unsigned long long;
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_141068950
{
    unsigned long long nValue;
    unsigned long long aStorage[4];

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
    ~Slot_141068950()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Node_141068950 { Node_141068950* next; unsigned int key; Slot_141068950 value; };
struct Map_141068950 { Size bucketsCount; Node_141068950** buckets; Size count; float maxLoad; };

static inline Size Hash_141068950(Size key) { Size h = key; h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull; h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull; return h ^ (h >> 33); }
static __forceinline Node_141068950** Locate_141068950(Node_141068950** link, unsigned int key) { Node_141068950* node = *link; while (node) { if (key == node->key) break; link = &node->next; node = node->next; } return link; }

struct Owner_141068950
{
    void* pVtbl;                    // 0x00
    Map_141068950 tMap;             // 0x08
    CRITICAL_SECTION tLock;         // 0x28
};

struct Removal_141068950
{
    void* pUnused;                  // 0x00
    Owner_141068950* pOwner;        // 0x08
    unsigned int nId;               // 0x10
};

// 0x0000000141068950
void sub_0000000141068950(Removal_141068950* pRemoval)
{
    Owner_141068950* pOwner = pRemoval->pOwner;
    unsigned int nId = pRemoval->nId;
    EnterCriticalSection(&pOwner->tLock);
    Map_141068950* pMap = &pOwner->tMap;
    if (pMap->buckets)
    {
        Node_141068950** link = Locate_141068950(&pMap->buckets[Hash_141068950(nId) & (pMap->bucketsCount - 1)], nId);
        Node_141068950* node = *link;
        if (node)
        {
            Node_141068950* next = node->next;
            node->value.~Slot_141068950();
            sub_0000000140B3AC60()->Free(node);
            *link = next;
            --pMap->count;
        }
    }
    LeaveCriticalSection(&pOwner->tLock);
}
