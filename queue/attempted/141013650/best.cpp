extern int g_0000000141D38140;   // 0x0000000141D38140
struct S { float scale; float offset; int n8; int nC; __int64 count; };

// 0x0000000141013650
S* sub_0000000141013650(S* s)
{
    s->scale = 1.0f;
    s->offset = 0.0f;
    s->n8 = 0;
    int n = g_0000000141D38140;
    s->nC = n;
    s->count = 1;
    return s;
}
