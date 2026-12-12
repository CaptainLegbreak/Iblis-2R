struct Ctx { void* a; void* pad8; void* b; void* pad18; int c; void* pad28; int d; int pad34; void* pad38; void* e; };
typedef void (*Fn)(void* a, void* b, int c, int d, void* e);

// 0x0000000140FC6DE0
void sub_0000000140FC6DE0(Ctx* c, void* unused, Fn fn)
{
    fn(c->a, c->b, c->c, c->d, c->e);
}
