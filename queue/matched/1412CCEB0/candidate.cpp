struct Obj_1412CCEB0
{
    char pad[0x38];
    void** ppFirst;
    char pad2[0x50 - 0x38 - 8];
    int* pCount;
};

// 0x00000001412CCEB0
long long sub_00000001412CCEB0(Obj_1412CCEB0* p)
{
    return *p->ppFirst ? *p->pCount : 0;
}
