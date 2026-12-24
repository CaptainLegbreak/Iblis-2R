struct Obj { char pad[0x12C]; bool ready; };
bool sub_0000000140F2A740(void* pTable);   // 0x0000000140F2A740
void sub_0000000140F2A7F0(Obj* o);   // 0x0000000140F2A7F0
// iblis: differs 0x140F2AA50 passes the object in rcx, which this callee reads; the other unit's declaration ignores it

// 0x0000000140F2AA50
bool sub_0000000140F2AA50(Obj* o)
{
    sub_0000000140F2A740((void*)o);
    sub_0000000140F2A7F0(o);
    o->ready = true;
    return true;
}
