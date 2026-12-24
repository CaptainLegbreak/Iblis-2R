struct Inner { void* a; void* b; void* c; };
struct Obj { char tag; char pad[7]; Inner in; };

// 0x00000001404B0B50
Obj* sub_00000001404B0B50(Obj* o)
{
    o->tag = 2;
    o->in = Inner();
    o->in.c = 0;
    o->in.b = 0;
    *(int*)&o->in.c = 0;
    return o;
}
