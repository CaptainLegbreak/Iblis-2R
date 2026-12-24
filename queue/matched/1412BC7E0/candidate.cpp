// Removes one key's entry from the owner's u64-keyed map of shared pointers: finds the node, drops its shared
// pointer (the last use destroys the object, the last weak deletes the count), frees the node and unlinks it.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

using Size = unsigned long long;
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

class RefCount_00000001410EBE00
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_1412BC7E0
{
    void* pObject;                                  // 0x00
    RefCount_00000001410EBE00* pRefCount;           // 0x08

    ~SharedPtr_1412BC7E0()
    {
        RefCount_00000001410EBE00* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Node_1412BC7E0 { Node_1412BC7E0* next; Size key; SharedPtr_1412BC7E0 value; };
struct Map_1412BC7E0 { Size bucketsCount; Node_1412BC7E0** buckets; Size count; float maxLoad; };

static inline Size Hash_1412BC7E0(Size key) { Size h = key; h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull; h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull; return h ^ (h >> 33); }
static __forceinline Node_1412BC7E0** Locate_1412BC7E0(Node_1412BC7E0** link, Size key) { Node_1412BC7E0* node = *link; while (node) { if (key == node->key) break; link = &node->next; node = node->next; } return link; }

struct Owner_1412BC7E0
{
    char pad0x00[0x18];
    Map_1412BC7E0 tMap;                             // 0x18
};

struct Removal_1412BC7E0
{
    void* pUnused;                                  // 0x00
    Owner_1412BC7E0* pOwner;                        // 0x08
    Size nKey;                                      // 0x10
};

// 0x00000001412BC7E0
void sub_00000001412BC7E0(Removal_1412BC7E0* pRemoval)
{
    Map_1412BC7E0* pMap = &pRemoval->pOwner->tMap;
    if (pMap->buckets)
    {
        Size nKey = pRemoval->nKey;
        Node_1412BC7E0** link = Locate_1412BC7E0(&pMap->buckets[Hash_1412BC7E0(nKey) & (pMap->bucketsCount - 1)], nKey);
        Node_1412BC7E0* node = *link;
        if (node)
        {
            Node_1412BC7E0* next = node->next;
            node->value.~SharedPtr_1412BC7E0();
            sub_0000000140B3AC60()->Free(node);
            *link = next;
            --pMap->count;
        }
    }
}
