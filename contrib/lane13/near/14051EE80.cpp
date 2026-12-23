#include <string.h>
struct Inner { void* a; void* b; void* c; };
struct Obj { char tag; char pad[7]; Inner in; };

// 0x000000014051EE80
Obj* sub_000000014051EE80(Obj* o)
{
    
    o->in = Inner();
    memset(&o->in.c, 0, sizeof(o->in.c));
    o->in.b = 0;
    *(int*)&o->in.c = 0;
    return o;
o->tag = 2;
}
