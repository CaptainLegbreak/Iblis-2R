// Removes one id's entry from a lock-guarded id map: under the owner's critical section, find the id's node, destroy
// the callback held in it, free the node and unlink it.
using Size = unsigned long long;
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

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

struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_1410ECC30
{
    unsigned long long nValue;
    unsigned long long aStorage[4];

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
    ~Slot_1410ECC30()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Node_1410ECC30 { Node_1410ECC30* next; unsigned int key; Slot_1410ECC30 value; };
struct Map_1410ECC30 { Size bucketsCount; Node_1410ECC30** buckets; Size count; float maxLoad; };

static inline Size Hash_1410ECC30(Size key) { Size h = key; h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull; h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull; return h ^ (h >> 33); }
static __forceinline Node_1410ECC30** Locate_1410ECC30(Node_1410ECC30** link, unsigned int key) { Node_1410ECC30* node = *link; while (node) { if (key == node->key) break; link = &node->next; node = node->next; } return link; }

struct Owner_1410ECC30
{
    void* pVtbl;                    // 0x00
    Map_1410ECC30 tMap;             // 0x08
    CRITICAL_SECTION tLock;         // 0x28
};

struct Removal_1410ECC30
{
    void* pUnused;                  // 0x00
    Owner_1410ECC30* pOwner;        // 0x08
    unsigned int nId;               // 0x10
};

// 0x00000001410ECC30
void sub_00000001410ECC30(Removal_1410ECC30* pRemoval)
{
    Owner_1410ECC30* pOwner = pRemoval->pOwner;
    unsigned int nId = pRemoval->nId;
    EnterCriticalSection(&pOwner->tLock);
    Map_1410ECC30* pMap = &pOwner->tMap;
    if (pMap->buckets)
    {
        Node_1410ECC30** link = Locate_1410ECC30(&pMap->buckets[Hash_1410ECC30(nId) & (pMap->bucketsCount - 1)], nId);
        Node_1410ECC30* node = *link;
        if (node)
        {
            Node_1410ECC30* next = node->next;
            node->value.~Slot_1410ECC30();
            sub_0000000140BB4BD0()->Free(node);
            *link = next;
            --pMap->count;
        }
    }
    LeaveCriticalSection(&pOwner->tLock);
}
