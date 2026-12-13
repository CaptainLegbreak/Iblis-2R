struct Entry78 { char b[0x78]; };
struct Obj { char pad[0x240]; Entry78 e[2]; char pad2[0x338 - 0x240 - 0xF0]; unsigned int n; };

// 0x0000000140F4A750
Entry78* sub_0000000140F4A750(Obj* p)
{
    return &p->e[1 - p->n];
}
