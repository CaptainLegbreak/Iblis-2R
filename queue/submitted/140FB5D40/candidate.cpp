struct Obj { char pad[0x12C]; bool ready; };
void sub_0000000140FB57F0(Obj* o);   // 0x0000000140FB57F0
void sub_0000000140FB5970(Obj* o);   // 0x0000000140FB5970
// iblis: differs 0x140FB5D40 passes the object in rcx, which this callee reads; the other unit's declaration ignores it

// 0x0000000140FB5D40
bool sub_0000000140FB5D40(Obj* o)
{
    sub_0000000140FB57F0(o);
    sub_0000000140FB5970(o);
    o->ready = true;
    return true;
}
