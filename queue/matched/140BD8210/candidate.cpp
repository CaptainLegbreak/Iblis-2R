struct Pair { void* a; void* b; };
struct Obj { void* p0; void* p8; };
struct World_140BCE7C0;
struct Text_140BCE7C0;
int sub_0000000140BCE7C0(World_140BCE7C0* pWorld, const Text_140BCE7C0* pKey, long long nIndex);   // 0x0000000140BCE7C0

// 0x0000000140BD8210
void sub_0000000140BD8210(Obj* o, const Pair* p, void** q)
{
    Pair t;
    t.a = p->a;
    t.b = p->b;
    sub_0000000140BCE7C0((World_140BCE7C0*)o->p8, (const Text_140BCE7C0*)&t, (long long)(*q));
}
