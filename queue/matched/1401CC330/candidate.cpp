struct Unit;
struct Owner;
void sub_0000000140281150(Unit* p,Owner* owner);   // 0x0000000140281150

// Forwards to 0x140281150 with a fixed second argument.
// 0x00000001401CC330
void sub_00000001401CC330(void* pArg)
{
    sub_0000000140281150((Unit*)pArg, 0);
}
