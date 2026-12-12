struct Obj { char pad[8]; unsigned int n; };

// 0x0000000140311A80
int sub_0000000140311A80(Obj* a, Obj* b)
{
    if (a->n > b->n)
        return -1;
    return a->n != b->n;
}
