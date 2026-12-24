#include <atomic>
#include <intrin.h>
#include <intrin.h>
struct Item_14078AEF0
{
    virtual void Destroy(int);
    volatile long uses;
};
struct Table_140EB9A20
{
    unsigned count, pad;
    Item_14078AEF0** ppItems;
    unsigned n10, n14;
};
void sub_000000014078AF50(Item_14078AEF0*); // 0x000000014078AF50
void sub_0000000140771F10(void**);          // 0x0000000140771F10
using Free_00000001405A5060 = void (*)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
// Non-original names; actual verified61D0E0 assignment semantics specialized by ordinary null argument.
inline void Assign(Item_14078AEF0** slot, Item_14078AEF0* value)
{
    auto old = *slot;
    if (value == old)
        return;
    if (value)
    {
        (++(*(std::atomic<int>*)(&value->uses)));
        old = *slot;
    }
    *slot = value;
    if (old && ((*(std::atomic<int>*)(&old->uses))--) == 1)
    {
        old->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(old, 0);
        else
            reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(old, 0);
    }
}
// 0x000000014078C610
void sub_000000014078C610(Table_140EB9A20* self)
{
    self->n14 = 0;
    self->n10 = self->count;
    for (unsigned i = 0; i < self->count; ++i)
    {
        if (self->ppItems[i])
            sub_000000014078AF50(self->ppItems[i]);
        Assign(&self->ppItems[i], nullptr);
    }
}
