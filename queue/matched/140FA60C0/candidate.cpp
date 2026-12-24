struct S { void* p[4]; void* a; void* b; int n; };

// 0x0000000140FA60C0
S* sub_0000000140FA60C0(S* s, void* a, void* b, int n)
{
    s->a = a;
    s->p[0] = 0;
    s->p[1] = 0;
    s->p[2] = 0;
    s->p[3] = 0;
    s->b = b;
    s->n = n;
    return s;
}
