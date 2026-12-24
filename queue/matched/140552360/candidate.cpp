struct Handle { void* p; };
struct Obj { void* v; void* p; };
void sub_00000001405059B0(Handle* h);   // 0x00000001405059B0

// 0x0000000140552360
void sub_0000000140552360(Obj* o, Handle h)
{
    h.p = o->p;
    sub_00000001405059B0(&h);
}
