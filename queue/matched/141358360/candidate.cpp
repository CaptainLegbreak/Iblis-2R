struct Obj_141358360
{
    char pad[0x38];
    void** ppFirst;
    char pad2[0x50 - 0x38 - 8];
    int* pCount;
};

// 0x0000000141358360
long long sub_0000000141358360(Obj_141358360* p)
{
    return *p->ppFirst ? *p->pCount : 0;
}
