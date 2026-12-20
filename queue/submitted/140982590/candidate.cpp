// iblis: std:c++17
using Size = unsigned long long;
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(Size nSize, Size nAlign); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct BlzIntHashTable;
void sub_0000000140097090_Rehash(BlzIntHashTable*, Size); // 0x0000000140097090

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
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

#include <new>

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_140982590
{
    unsigned long long nValue;
    unsigned long long aStorage[4];

    Slot_140982590() { aStorage[0] = 0; aStorage[1] = 0; aStorage[2] = 0; aStorage[3] = 0; nValue = 1; }
    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
    void Assign(const Slot_140982590* pOther)
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
        sub_000000014008F8C0(&nValue, &pOther->nValue);
    }
};

struct Value_140982590
{
    int nValue;
    int nUnused;
    Slot_140982590 tCallback;
    Value_140982590() : nValue(0), nUnused(0) {}
};

struct Node_140982590 { Node_140982590* next; int key; Value_140982590 value; };
struct Map_140982590 { Size bucketsCount; Node_140982590** buckets; Size count; float maxLoad; };

static inline Size Hash_140982590(long long key) { Size h = key; h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull; h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull; return h ^ (h >> 33); }
static inline void Rehash_140982590(Map_140982590* p, Size n) { sub_0000000140097090_Rehash(reinterpret_cast<BlzIntHashTable*>(p), n); }
static __forceinline Node_140982590** Locate_140982590(Node_140982590** link, int key) { Node_140982590* node = *link; while (node) { if (key == node->key) break; link = &node->next; node = node->next; } return link; }
static __forceinline Node_140982590* FindOrInsert_140982590(Map_140982590* self, const int* key)
{
    if (!self->buckets) Rehash_140982590(self, self->bucketsCount);
    Node_140982590** bucket = &self->buckets[Hash_140982590(*key) & (self->bucketsCount - 1)];
    Node_140982590** link = Locate_140982590(bucket, *key);
    if (!*link)
    {
        auto node = static_cast<Node_140982590*>(sub_0000000140BB4BD0()->Allocate(sizeof(Node_140982590), 16));
        node->next = *bucket; node->key = *key; new (&node->value) Value_140982590;
        *bucket = node; ++self->count;
        if (float(self->count) / float(self->bucketsCount) > self->maxLoad) Rehash_140982590(self, self->bucketsCount * 2);
        return node;
    }
    return *link;
}

struct Registry_140982590
{
    char unk00[0x30];
    Map_140982590 tMap;
};

// 0x0000000140982590
Registry_140982590* sub_0000000140982590(Registry_140982590* self, int nKey, int nValue, const Slot_140982590* pCallback)
{
    Map_140982590* pMap = &self->tMap;
    if (!pMap->buckets)
        Rehash_140982590(pMap, pMap->bucketsCount);
    Node_140982590** bucket = &pMap->buckets[Hash_140982590(nKey) & (pMap->bucketsCount - 1)];
    Node_140982590* node = *Locate_140982590(bucket, nKey);
    if (!node)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        node = static_cast<Node_140982590*>(pAllocator->Allocate(sizeof(Node_140982590), 16));
        node->next = *bucket;
        node->key = nKey;
        new (&node->value) Value_140982590;
        *bucket = node;
        ++pMap->count;
        if (float(pMap->count) / float(pMap->bucketsCount) > pMap->maxLoad)
            Rehash_140982590(pMap, pMap->bucketsCount * 2);
    }
    Value_140982590* pEntry = &node->value;
    pEntry->nValue = nValue;
    pEntry->tCallback.Assign(pCallback);
    return self;
}
