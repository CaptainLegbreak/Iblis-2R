struct Obj { char pad[0x12C]; bool ready; };
void sub_0000000140F314C0(Obj* o);   // 0x0000000140F314C0
void sub_0000000140F31640(Obj* o);   // 0x0000000140F31640
// iblis: differs 0x140F31A10 passes the object in rcx, which this callee reads; the other unit's declaration ignores it

// 0x0000000140F31A10
bool sub_0000000140F31A10(Obj* o)
{
    sub_0000000140F314C0(o);
    sub_0000000140F31640(o);
    o->ready = true;
    return true;
}
