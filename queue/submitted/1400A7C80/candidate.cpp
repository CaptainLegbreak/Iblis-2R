struct G;
G* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs 0x140648E30 declares it void() because it ignores the result; it returns the object whose field this sets
void sub_0000000140872230(G* g, int n);   // 0x0000000140872230
struct Msg { int n; };

// 0x00000001400A7C80
void sub_00000001400A7C80(void* unused, Msg* m)
{
    int n = m->n;
    G* g = sub_000000014085BA30();
    sub_0000000140872230(g, n);
}
