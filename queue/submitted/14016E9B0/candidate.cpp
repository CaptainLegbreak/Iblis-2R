struct Entry { char pad[0x10]; const bool* pValue; };
struct Node { Node* pNext; unsigned long long nKey; Entry* pEntry; };
struct Map { unsigned long long nBuckets; Node** ppBuckets; };

// 0x000000014016E9B0
bool sub_000000014016E9B0(const Map* m)
{
    if (!m->ppBuckets)
        return false;
    Node** pp = &m->ppBuckets[(m->nBuckets - 1) & 0xB2736CC213D5F07Dull];
    for (Node* n = *pp; n && n->nKey != 0xD3CE2DA43E331062ull; n = n->pNext)
        pp = &n->pNext;
    Node* f = *pp;
    if (!f)
        return false;
    return *f->pEntry->pValue;
}
