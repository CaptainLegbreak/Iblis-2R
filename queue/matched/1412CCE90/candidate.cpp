struct Obj_1412CCE90
{
    char pad[0x40];
    void** ppFirst;
    char pad2[0x58 - 0x40 - 8];
    int* pCount;
};

// 0x00000001412CCE90
long long sub_00000001412CCE90(Obj_1412CCE90* p)
{
    return *p->ppFirst ? *p->pCount : 0;
}
