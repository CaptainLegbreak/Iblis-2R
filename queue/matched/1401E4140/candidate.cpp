struct Obj { char pad[0x40]; void* a; char pad2[8]; void* b; };
void sub_00000001401E3E90(Obj* o);   // 0x00000001401E3E90
// iblis: differs the other unit declares it without parameters; this call passes the object in rcx

// 0x00000001401E4140
void sub_00000001401E4140(Obj* o)
{
    sub_00000001401E3E90(o);
    o->b = o->a;
}
