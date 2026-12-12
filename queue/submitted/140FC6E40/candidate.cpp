struct Ctx { void* a; void* pad8; void* b; void* pad18; void* c; void* pad28; int d; int pad34; void* pad38; int e; };
typedef void (*Fn)(void* a, void* b, void* c, int d, int e);

// 0x0000000140FC6E40
void sub_0000000140FC6E40(Ctx* c, void* unused, Fn fn)
{
    fn(c->a, c->b, c->c, c->d, c->e);
}
