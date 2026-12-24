bool sub_0000000140E6DE50(void* a, void* b, void** ppOut); // 0x0000000140E6DE50

struct Obj_140E6E130 { char pad[0x18]; void* pCached; };

// 0x0000000140E6E130
bool sub_0000000140E6E130(Obj_140E6E130* p, void* a, void* b)
{
    if (p->pCached)
        return true;
    return sub_0000000140E6DE50(a, b, &p->pCached);
}
