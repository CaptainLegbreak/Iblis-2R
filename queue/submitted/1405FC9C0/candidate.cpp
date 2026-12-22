// Converts the given position with 0x1405FC830 and sends the world a command that carries this object, the position
// and its converted form (no entity: 0xFFFFF).
#include <new>
struct Vector3_1405FC9C0
{
    float x, y, z;

    Vector3_1405FC9C0() {}
};
struct World_1405FC700;
World_1405FC700* sub_00000001406DB100();   // 0x00000001406DB100
// iblis: differs the world, whose registry it holds

struct Command_1405FC700;
void sub_00000001406DB760(World_1405FC700* pWorld, unsigned int nEntity, Command_1405FC700* pCommand, int nFlags);   // 0x00000001406DB760

struct Owner_1405FC9C0
{
    Vector3_1405FC9C0 sub_00000001405FC830(const Vector3_1405FC9C0& tFrom);   // 0x00000001405FC830
    void sub_00000001405FC9C0(const Vector3_1405FC9C0& tFrom);
};

extern void* g_000000014173B338[];   // 0x000000014173B338

// What the command carries.
struct Captures_1405FC9C0
{
    Owner_1405FC9C0* pOwner;                // 0x00
    Vector3_1405FC9C0 tFrom;                // 0x08
    Vector3_1405FC9C0 tTo;                  // 0x14
};
struct Handler_1405FC9C0
{
    void** pVtbl;                           // 0x00
    Captures_1405FC9C0 tCaptures;           // 0x08

    Handler_1405FC9C0(const Captures_1405FC9C0& t) : pVtbl(g_000000014173B338), tCaptures(t) {}
};
struct Storage_1405FC9C0
{
    unsigned long long aStorage[8];
    bool bHeld;                             // 0x40
};
struct Command_1405FC9C0 : Storage_1405FC9C0
{
    Command_1405FC9C0(const Captures_1405FC9C0& t) : Storage_1405FC9C0() { new (aStorage) Handler_1405FC9C0(t); bHeld = true; }
    ~Command_1405FC9C0()
    {
        if (bHeld)
            ((void (*)(void*, int))(*(void***)aStorage)[0])(aStorage, 0);
    }
};

// 0x00000001405FC9C0
void Owner_1405FC9C0::sub_00000001405FC9C0(const Vector3_1405FC9C0& tFrom)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    [&]() -> void
    {
    Vector3_1405FC9C0 tTo = sub_00000001405FC830(tFrom);
    World_1405FC700* pWorld = sub_00000001406DB100();
    Command_1405FC9C0 tCommand(Captures_1405FC9C0{ this, tFrom, tTo });
    sub_00000001406DB760(pWorld, 0xFFFFF, reinterpret_cast<Command_1405FC700*>(&tCommand), 1);
    }();
}
