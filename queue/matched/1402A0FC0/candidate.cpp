#include <atomic>
// Non-original partial cache-entry reference count/key/link prefixes.
struct Node_1402A0FC0
{
    char pad[0x104];
    std::atomic<long> refs;
    void* key;
    Node_1402A0FC0* next;
};
struct Owner_1402A0FC0
{
    void* key;
};
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern _RTL_SRWLOCK g_0000000141D262E8; // 0x0000000141D262E8
struct Cache;
extern Cache* g_0000000141DEC910;   // 0x0000000141DEC910
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void sub_00000001402A0C70(void*); // 0x00000001402A0C70
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Non-original single-pointer iterator result view of the same list search.
struct Iterator
{
    Node_1402A0FC0* node;
    Iterator(Node_1402A0FC0* value)
        : node(value)
    {
    }
    explicit operator bool() const
    {
        return node > nullptr;
    }
};
inline Iterator Find(Node_1402A0FC0* node, void* key, Node_1402A0FC0*& previous) { previous = nullptr; if (node) { void* k = key; do { if (node->key == k) return Iterator(node); previous = node; node = node->next; } while (node); } return Iterator(nullptr); }
// 0x00000001402A0FC0
void sub_00000001402A0FC0(Owner_1402A0FC0* owner)
{
    if (!owner->key)
        return;
    AcquireSRWLockExclusive(&g_0000000141D262E8);
    Node_1402A0FC0* previous;
    void* k_ = owner->key; auto found = Find((*(Node_1402A0FC0**)&g_0000000141DEC910), k_, previous);
    auto node = found.node;
    if (found && node->refs.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        if (previous)
            previous->next = node->next;
        else
            (*(Node_1402A0FC0**)&g_0000000141DEC910) = node->next;
        ReleaseSRWLockExclusive(&g_0000000141D262E8);
        sub_00000001402A0C70(owner->key);
        sub_0000000140B3AC60()->Free(node);
        owner->key = nullptr;
    }
    else
        ReleaseSRWLockExclusive(&g_0000000141D262E8);
}
