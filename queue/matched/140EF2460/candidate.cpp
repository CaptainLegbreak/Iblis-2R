bool sub_0000000140EF2180(void* a, void* b, void** ppOut); // 0x0000000140EF2180

struct Obj_140EF2460 { char pad[0x18]; void* pCached; };

// 0x0000000140EF2460
bool sub_0000000140EF2460(Obj_140EF2460* p, void* a, void* b)
{
    if (p->pCached)
        return true;
    return sub_0000000140EF2180(a, b, &p->pCached);
}
