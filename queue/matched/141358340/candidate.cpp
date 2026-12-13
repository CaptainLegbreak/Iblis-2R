struct Obj_141358340
{
    char pad[0x40];
    void** ppFirst;
    char pad2[0x58 - 0x40 - 8];
    int* pCount;
};

// 0x0000000141358340
long long sub_0000000141358340(Obj_141358340* p)
{
    return *p->ppFirst ? *p->pCount : 0;
}
