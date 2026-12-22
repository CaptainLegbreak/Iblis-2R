#include <intrin.h>
#include <new>
#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs verified initializer result unused.
struct Heap;
struct Vtable
{
    void* slot0;
    void* (*Allocate)(Heap*, unsigned, unsigned);
};
struct Heap
{
    Vtable* pVtbl;
};
extern Heap g_0000000141D0B100; // 0x0000000141D0B100
// iblis: differs typed view of actual heap allocator slot8.
#pragma pack(push, 1)
struct Event_1403C9BB0
{
    unsigned char type;
    union
    {
        char zero[11]{};
        struct
        {
            char unknown[3];
            int x, y;
        };
    };
    int index, a, b, mode = 6, id = 0;
    void* context;
    Event_1403C9BB0 *next = nullptr, *previous = nullptr;
    Event_1403C9BB0() = default;
};
#pragma pack(pop)
struct Object
{
    char pad[0xe0];
    Event_1403C9BB0* last;
};
struct UnitRef
{
    int type;
    char pad4[4];
    int id;
};
// 0x00000001403C9BB0
Event_1403C9BB0* sub_00000001403C9BB0(void*, Object* object, int type, int index, int a, int b, void* context, int x, int y, UnitRef* unit)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Event_1403C9BB0*
    {
    if (!object)
        return nullptr;
    sub_00000001407D0100();
    auto event = new (g_0000000141D0B100.pVtbl->Allocate(&g_0000000141D0B100, sizeof(Event_1403C9BB0), 16)) Event_1403C9BB0;
    // non-original: zero-code memory boundary preserves completed default member initialization before caller assignments.
    _ReadWriteBarrier();
    event->a = a;
    event->b = b;
    event->context = context;
    event->id = -1;
    event->type = static_cast<unsigned char>(type);
    event->index = index;
    event->previous = object->last;
    event->x = x;
    event->y = y;
    // non-original: complete payload stores before loading the optional unit reference.
    _ReadWriteBarrier();
    if (unit)
    {
        event->mode = unit->type;
        event->id = unit->id;
    }
    if (object->last)
        object->last->next = event;
    object->last = event;
    return event;
    }();
}
