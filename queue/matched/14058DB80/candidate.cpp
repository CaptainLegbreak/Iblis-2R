// Converts the given position with 0x14058DA40 and sends the world a command that carries this object, the position
// and its converted form (no entity: 0xFFFFF).
#include <new>
struct Vector3_14058DB80
{
    float x, y, z;

    Vector3_14058DB80() {}
};
struct World_14058D910;
World_14058D910* sub_000000014066B4D0();   // 0x000000014066B4D0
// iblis: differs the world, whose registry it holds

struct Command_14058D910;
void sub_000000014066BB30(World_14058D910* pWorld, unsigned int nEntity, Command_14058D910* pCommand, int nFlags);   // 0x000000014066BB30

struct Owner_14058DB80
{
    Vector3_14058DB80 sub_000000014058DA40(const Vector3_14058DB80& tFrom);   // 0x000000014058DA40
    void sub_000000014058DB80(const Vector3_14058DB80& tFrom);
};

extern void* g_000000014164E758[];   // 0x000000014164E758

// What the command carries.
struct Captures_14058DB80
{
    Owner_14058DB80* pOwner;                // 0x00
    Vector3_14058DB80 tFrom;                // 0x08
    Vector3_14058DB80 tTo;                  // 0x14
};
struct Handler_14058DB80
{
    void** pVtbl;                           // 0x00
    Captures_14058DB80 tCaptures;           // 0x08

    Handler_14058DB80(const Captures_14058DB80& t) : pVtbl(g_000000014164E758), tCaptures(t) {}
};
struct Storage_14058DB80
{
    unsigned long long aStorage[8];
    bool bHeld;                             // 0x40
};
struct Command_14058DB80 : Storage_14058DB80
{
    Command_14058DB80(const Captures_14058DB80& t) : Storage_14058DB80() { new (aStorage) Handler_14058DB80(t); bHeld = true; }
    ~Command_14058DB80()
    {
        if (bHeld)
            ((void (*)(void*, int))(*(void***)aStorage)[0])(aStorage, 0);
    }
};

// 0x000000014058DB80
void Owner_14058DB80::sub_000000014058DB80(const Vector3_14058DB80& tFrom)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    [&]() -> void
    {
    Vector3_14058DB80 tTo = sub_000000014058DA40(tFrom);
    World_14058D910* pWorld = sub_000000014066B4D0();
    Command_14058DB80 tCommand(Captures_14058DB80{ this, tFrom, tTo });
    sub_000000014066BB30(pWorld, 0xFFFFF, reinterpret_cast<Command_14058D910*>(&tCommand), 1);
    }();
}
