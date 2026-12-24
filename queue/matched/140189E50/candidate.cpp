struct Unit;
struct Owner;
void sub_000000014023A1B0(Unit* p,Owner* owner);   // 0x000000014023A1B0

// Forwards to 0x14023A1B0 with a fixed second argument.
// 0x0000000140189E50
void sub_0000000140189E50(void* pArg)
{
    sub_000000014023A1B0((Unit*)pArg, 0);
}
