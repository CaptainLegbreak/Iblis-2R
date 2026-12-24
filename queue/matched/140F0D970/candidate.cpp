struct Obj { char pad[0x14]; unsigned short flags; };
void sub_0000000140F0D9B0(Obj* o);   // 0x0000000140F0D9B0
void sub_0000000140F0DC50(Obj* o);   // 0x0000000140F0DC50

// 0x0000000140F0D970
bool sub_0000000140F0D970(Obj* o)
{
    o->flags &= ~8;
    sub_0000000140F0D9B0(o);
    sub_0000000140F0DC50(o);
    return true;
}
