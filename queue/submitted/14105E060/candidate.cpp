struct Obj { char pad[0x60]; float a; float b; };

// 0x000000014105E060
float sub_000000014105E060(Obj* p)
{
    float a = p->a;
    return (a * p->b) * (a * 1.04719758f);
}
