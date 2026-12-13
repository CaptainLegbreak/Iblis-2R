struct S { void* p[4]; void* a; void* b; int n; };

// 0x000000014102A390
S* sub_000000014102A390(S* s, void* a, void* b, int n)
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
