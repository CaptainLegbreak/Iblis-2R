struct E { __int64 a; __int64 b; };
struct Obj { char pad[0x38]; E* e; };

// 0x0000000140539150
void sub_0000000140539150(Obj* o, unsigned __int64 i, unsigned __int64 j)
{
    E* e = o->e;
    E t = e[i];
    e[i] = e[j];
    e[j] = t;
}
