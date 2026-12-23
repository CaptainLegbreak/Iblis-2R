#include <atomic>
#include <intrin.h>
#include <intrin.h>
struct Item_1407FC010
{
    virtual void Destroy(int);
    volatile long uses;
};
struct Table_140F3DD50
{
    unsigned count, pad;
    Item_1407FC010** ppItems;
    unsigned n10, n14;
};
void sub_00000001407FC070(Item_1407FC010*); // 0x00000001407FC070
void sub_00000001407E3030(void**);          // 0x00000001407E3030
using Free_0000000140614050 = void (*)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
// Non-original names; actual verified61D0E0 assignment semantics specialized by ordinary null argument.
inline void Assign(Item_1407FC010** slot, Item_1407FC010* value)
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
        if (g_0000000141DE7278)
            g_0000000141DE7278(old, 0);
        else
            reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(old, 0);
    }
}
// 0x00000001407FD730
void sub_00000001407FD730(Table_140F3DD50* self)
{
    self->n14 = 0;
    self->n10 = self->count;
    for (unsigned i = 0; i < self->count; ++i)
    {
        if (self->ppItems[i])
            sub_00000001407FC070(self->ppItems[i]);
        Assign(&self->ppItems[i], nullptr);
    }
}
