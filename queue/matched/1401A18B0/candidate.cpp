struct Obj { char pad[0x40]; void* a; char pad2[8]; void* b; };
void sub_00000001401A1600(Obj* o);   // 0x00000001401A1600
// iblis: differs the other unit declares it without parameters; this call passes the object in rcx

// 0x00000001401A18B0
void sub_00000001401A18B0(Obj* o)
{
    sub_00000001401A1600(o);
    o->b = o->a;
}
