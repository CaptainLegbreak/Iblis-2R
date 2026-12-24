struct Obj { char pad[8]; unsigned int n; };

// 0x00000001402C8A50
int sub_00000001402C8A50(Obj* a, Obj* b)
{
    if (a->n > b->n)
        return -1;
    return a->n != b->n;
}
