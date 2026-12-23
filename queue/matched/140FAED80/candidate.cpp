struct Obj { char pad[0x12C]; bool ready; };
bool sub_0000000140FAEA70(void* pTable);   // 0x0000000140FAEA70
void sub_0000000140FAEB20(Obj* o);   // 0x0000000140FAEB20
// iblis: differs 0x140FAED80 passes the object in rcx, which this callee reads; the other unit's declaration ignores it

// 0x0000000140FAED80
bool sub_0000000140FAED80(Obj* o)
{
    sub_0000000140FAEA70((void*)o);
    sub_0000000140FAEB20(o);
    o->ready = true;
    return true;
}
