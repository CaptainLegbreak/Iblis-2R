// Converts the given position with 0x1405FC830 and sends the world a command that carries this object, the position
// and its converted form (no entity: 0xFFFFF).
struct Vector3_1405FC9C0
{
    float x, y, z;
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
// An optional polymorphic command: the object (its vtable first) and whether one is held.
struct Command_1405FC9C0
{
    void** pVtbl;                           // 0x00
    Captures_1405FC9C0 tCaptures;           // 0x08
    unsigned long long aRest[3];            // 0x28
    bool bHeld;                             // 0x40
    char aPad[7];
};

// 0x00000001405FC9C0
void Owner_1405FC9C0::sub_00000001405FC9C0(const Vector3_1405FC9C0& tFrom)
{
    Vector3_1405FC9C0 tTo = sub_00000001405FC830(tFrom);
    World_1405FC700* pWorld = sub_00000001406DB100();
    Captures_1405FC9C0 tCaptures = { this, tFrom, tTo };
    Command_1405FC9C0 tCommand = { g_000000014173B338, tCaptures, {}, true };
    sub_00000001406DB760(pWorld, 0xFFFFF, reinterpret_cast<Command_1405FC700*>(&tCommand), 1);
    if (tCommand.bHeld)
        ((void (*)(Command_1405FC9C0*, int))tCommand.pVtbl[0])(&tCommand, 0);
}
