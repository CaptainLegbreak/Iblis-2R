// 0x0000000140E33B20
struct Obj_140E33B20 {
    char pad0[0x48];
    int nCount;
    char pad4c[0x58 - 0x4C];
    unsigned long long nSize;
};
bool sub_0000000140E33890(Obj_140E33B20* p, void* pOut, unsigned int nBytes);   // 0x0000000140E33890

// 0x0000000140E33B20
int sub_0000000140E33B20(Obj_140E33B20* p)
{
    char buf[16] = {};
    if (p->nCount > 0) {
        if (!sub_0000000140E33890(p, buf, 0x10))
            return -1;
        if (p->nSize < 0x10)
            return -1;
    }
    return -(p->nCount != 0);
}
