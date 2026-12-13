struct Obj { char pad[0x14]; unsigned short flags; };
void sub_0000000140F91CE0(Obj* o);   // 0x0000000140F91CE0
void sub_0000000140F91F80(Obj* o);   // 0x0000000140F91F80

// 0x0000000140F91CA0
bool sub_0000000140F91CA0(Obj* o)
{
    o->flags &= ~8;
    sub_0000000140F91CE0(o);
    sub_0000000140F91F80(o);
    return true;
}
