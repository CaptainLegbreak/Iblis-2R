#include <intrin.h>
#include <new>
#include <cstring>
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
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
extern Heap g_0000000141C1BEE0; // 0x0000000141C1BEE0
// iblis: differs typed view of actual heap allocator slot8.
#pragma pack(push, 1)
struct Event_14037DF00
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
    Event_14037DF00 *next = nullptr, *previous = nullptr;
    Event_14037DF00() = default;
};
#pragma pack(pop)
struct Object
{
    char pad[0xe0];
    Event_14037DF00* last;
};
struct UnitRef
{
    int type;
    char pad4[4];
    int id;
};
// 0x000000014037DF00
Event_14037DF00* sub_000000014037DF00(void*, Object* object, int type, int index, int a, int b, void* context, int x, int y, UnitRef* unit)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Event_14037DF00*
    {
    if (!object)
        return nullptr;
    sub_000000014075F1C0();
    auto event = new (g_0000000141C1BEE0.pVtbl->Allocate(&g_0000000141C1BEE0, sizeof(Event_14037DF00), 16)) Event_14037DF00;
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
