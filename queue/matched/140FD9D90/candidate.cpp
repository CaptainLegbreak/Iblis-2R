struct Obj { char pad[0x60]; float a; float b; };

// 0x0000000140FD9D90
float sub_0000000140FD9D90(Obj* p)
{
    float a = p->a;
    return (a * p->b) * (a * 1.04719758f);
}
