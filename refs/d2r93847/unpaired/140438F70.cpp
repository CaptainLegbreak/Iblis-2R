struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;
using D2UnitEventCallback = int (*)(D2GameStrc*, int, D2UnitStrc*, D2UnitStrc*, D2DamageStrc*, int, int);
extern D2UnitEventCallback gUnitEventCallbacks[41]; // 0x000000014238E5C0

// The index is a nonnegative internal unit-event identifier.
// 0x0000000140438F70
bool SKILLS_IsUnitEventCallback(int nEvent, D2UnitEventCallback pCallback)
{
    if (nEvent < 41)
        return pCallback == gUnitEventCallbacks[nEvent];
    return false;
}

