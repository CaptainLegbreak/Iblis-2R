struct Pair { void* a; void* b; };
struct Obj { void* p0; void* p8; };
struct World_140C49BF0;
struct Text_140C49BF0;
int sub_0000000140C49BF0(World_140C49BF0* pWorld, const Text_140C49BF0* pKey, long long nIndex);   // 0x0000000140C49BF0

// 0x0000000140C53630
void sub_0000000140C53630(Obj* o, const Pair* p, void** q)
{
    Pair t;
    t.a = p->a;
    t.b = p->b;
    sub_0000000140C49BF0((World_140C49BF0*)o->p8, (const Text_140C49BF0*)&t, (long long)(*q));
}
