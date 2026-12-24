// iblis: std:c++17
using Size = unsigned long long;
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(Size nSize, Size nAlign); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct BlzIntHashTable;
void sub_0000000140086A40_Rehash(BlzIntHashTable*, Size); // 0x0000000140086A40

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
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

#include <new>

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_14090F9F0
{
    unsigned long long nValue;
    unsigned long long aStorage[4];

    Slot_14090F9F0() { aStorage[0] = 0; aStorage[1] = 0; aStorage[2] = 0; aStorage[3] = 0; nValue = 1; }
    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
    void Assign(const Slot_14090F9F0* pOther)
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
        sub_000000014007FF80(&nValue, &pOther->nValue);
    }
};

struct Value_14090F9F0
{
    int nValue;
    int nUnused;
    Slot_14090F9F0 tCallback;
    Value_14090F9F0() : nValue(0), nUnused(0) {}
};

struct Node_14090F9F0 { Node_14090F9F0* next; int key; Value_14090F9F0 value; };
struct Map_14090F9F0 { Size bucketsCount; Node_14090F9F0** buckets; Size count; float maxLoad; };

static inline Size Hash_14090F9F0(long long key) { Size h = key; h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull; h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull; return h ^ (h >> 33); }
static inline void Rehash_14090F9F0(Map_14090F9F0* p, Size n) { sub_0000000140086A40_Rehash(reinterpret_cast<BlzIntHashTable*>(p), n); }
static __forceinline Node_14090F9F0** Locate_14090F9F0(Node_14090F9F0** link, int key) { Node_14090F9F0* node = *link; while (node) { if (key == node->key) break; link = &node->next; node = node->next; } return link; }
static __forceinline Node_14090F9F0* FindOrInsert_14090F9F0(Map_14090F9F0* self, const int* key)
{
    if (!self->buckets) Rehash_14090F9F0(self, self->bucketsCount);
    Node_14090F9F0** bucket = &self->buckets[Hash_14090F9F0(*key) & (self->bucketsCount - 1)];
    Node_14090F9F0** link = Locate_14090F9F0(bucket, *key);
    if (!*link)
    {
        auto node = static_cast<Node_14090F9F0*>(sub_0000000140B3AC60()->Allocate(sizeof(Node_14090F9F0), 16));
        node->next = *bucket; node->key = *key; new (&node->value) Value_14090F9F0;
        *bucket = node; ++self->count;
        if (float(self->count) / float(self->bucketsCount) > self->maxLoad) Rehash_14090F9F0(self, self->bucketsCount * 2);
        return node;
    }
    return *link;
}

struct Registry_14090F9F0
{
    char unk00[0x30];
    Map_14090F9F0 tMap;
};

// 0x000000014090F9F0
Registry_14090F9F0* sub_000000014090F9F0(Registry_14090F9F0* self, int nKey, int nValue, const Slot_14090F9F0* pCallback)
{
    Map_14090F9F0* pMap = &self->tMap;
    if (!pMap->buckets)
        Rehash_14090F9F0(pMap, pMap->bucketsCount);
    Node_14090F9F0** bucket = &pMap->buckets[Hash_14090F9F0(nKey) & (pMap->bucketsCount - 1)];
    Node_14090F9F0* node = *Locate_14090F9F0(bucket, nKey);
    if (!node)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        node = static_cast<Node_14090F9F0*>(pAllocator->Allocate(sizeof(Node_14090F9F0), 16));
        node->next = *bucket;
        node->key = nKey;
        new (&node->value) Value_14090F9F0;
        *bucket = node;
        ++pMap->count;
        if (float(pMap->count) / float(pMap->bucketsCount) > pMap->maxLoad)
            Rehash_14090F9F0(pMap, pMap->bucketsCount * 2);
    }
    Value_14090F9F0* pEntry = &node->value;
    pEntry->nValue = nValue;
    pEntry->tCallback.Assign(pCallback);
    return self;
}
