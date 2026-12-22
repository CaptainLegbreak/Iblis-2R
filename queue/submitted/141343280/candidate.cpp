// Removes one key's entry from the owner's u64-keyed map of shared pointers: finds the node, drops its shared
// pointer (the last use destroys the object, the last weak deletes the count), frees the node and unlinks it.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

using Size = unsigned long long;
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

class RefCount_00000001411702B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_141343280
{
    void* pObject;                                  // 0x00
    RefCount_00000001411702B0* pRefCount;           // 0x08

    ~SharedPtr_141343280()
    {
        RefCount_00000001411702B0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Node_141343280 { Node_141343280* next; Size key; SharedPtr_141343280 value; };
struct Map_141343280 { Size bucketsCount; Node_141343280** buckets; Size count; float maxLoad; };

static inline Size Hash_141343280(Size key) { Size h = key; h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull; h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull; return h ^ (h >> 33); }
static __forceinline Node_141343280** Locate_141343280(Node_141343280** link, Size key) { Node_141343280* node = *link; while (node) { if (key == node->key) break; link = &node->next; node = node->next; } return link; }

struct Owner_141343280
{
    char pad0x00[0x18];
    Map_141343280 tMap;                             // 0x18
};

struct Removal_141343280
{
    void* pUnused;                                  // 0x00
    Owner_141343280* pOwner;                        // 0x08
    Size nKey;                                      // 0x10
};

// 0x0000000141343280
void sub_0000000141343280(Removal_141343280* pRemoval)
{
    Map_141343280* pMap = &pRemoval->pOwner->tMap;
    if (pMap->buckets)
    {
        Size nKey = pRemoval->nKey;
        Node_141343280** link = Locate_141343280(&pMap->buckets[Hash_141343280(nKey) & (pMap->bucketsCount - 1)], nKey);
        Node_141343280* node = *link;
        if (node)
        {
            Node_141343280* next = node->next;
            node->value.~SharedPtr_141343280();
            sub_0000000140BB4BD0()->Free(node);
            *link = next;
            --pMap->count;
        }
    }
}
