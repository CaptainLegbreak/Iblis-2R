struct Entry { char pad[0x10]; const bool* pValue; };
struct Array { Array* pNext; unsigned long long nKey; Entry* pEntry; };
struct Map { unsigned long long nBuckets; Array** ppBuckets; };

// 0x0000000140D4F460
bool sub_0000000140D4F460(const Map* m)
{
    if (!m->ppBuckets)
        return false;
    Array** pp = &m->ppBuckets[(m->nBuckets - 1) & 0xCE4FF7EAD0A7B580ull];
    for (Array* n = *pp; n && n->nKey != 0x6D1499B6F40DEE88ull; n = n->pNext)
        pp = &n->pNext;
    Array* f = *pp;
    if (!f)
        return false;
    return *f->pEntry->pValue;
}
