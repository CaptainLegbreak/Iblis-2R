# usage: gen_intmap.py VA NODESIZE VALUEFIELDS(";"-separated C++ member lines) [grow]
import sys
va, nodesize, fields = sys.argv[1], int(sys.argv[2], 0), sys.argv[3]
grow = len(sys.argv) > 4 and sys.argv[4] == 'grow'
members = '\n'.join('    ' + f.strip() + ';' for f in fields.split(';') if f.strip())
growdecl = 'bool sub_0000000140097CE0(BlzIntHashTable*);   // 0x140097CE0\n// iblis: differs Same table prefix as canonical Hash_1405BBDA0 view; actual rehash template uses BlzIntHashTable.\n' if grow else ''
growcode = '        sub_0000000140097CE0(map);' if grow else '''        if ((float)map->nSize / (float)map->nBucketCount > map->fMaxLoadFactor)
            sub_0000000140097090_Rehash(map, map->nBucketCount * 2);'''
src = '''#include <new>
struct Node_%(va)s;
struct BlzIntHashTable
{
    unsigned long long nBucketCount;
    Node_%(va)s** ppBuckets;
    unsigned long long nSize;
    float fMaxLoadFactor;
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140097090
// iblis: differs Actual independently EQUAL97090 rehash definition uses BlzIntHashTable; older Hash_1405BBDA0 declaration is same prefix viewed by grow helper.
%(growdecl)sstruct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x140BB4BD0
struct VTable
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Value_%(va)s
{
%(members)s
};

struct Node_%(va)s
{
    Node_%(va)s* pNext;                      // 0x00
    int nKey;                                   // 0x08
    Value_%(va)s tValue;                // 0x10
};
static_assert(sizeof(Node_%(va)s) == %(nodesize)d, "node size");

inline unsigned long long Hash(const int& key)
{
    unsigned long long x = static_cast<long long>(key);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_%(va)s** FindLink(Node_%(va)s** link, int key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

inline Node_%(va)s* GetNode(BlzIntHashTable* map, const int* key)
{
    if (!map->ppBuckets)
        sub_0000000140097090_Rehash(map, map->nBucketCount);
    auto bucket = &map->ppBuckets[Hash(*key) & (map->nBucketCount - 1)];
    auto link = FindLink(bucket, *key);
    if (!*link)
    {
        auto allocator = sub_0000000140BB4BD0();
        auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
        auto node = static_cast<Node_%(va)s*>(allocate(allocator, sizeof(Node_%(va)s), 16));
        node->pNext = *bucket;
        node->nKey = *key;
        new (&node->tValue) Value_%(va)s();
        *bucket = node;
        ++map->nSize;
%(growcode)s
        return node;
    }
    return *link;
}

// The value stored under the key, inserted value-initialised when missing (blz hash map of ints, operator[]).
// 0x0000000%(va)s
Value_%(va)s* sub_0000000%(va)s(BlzIntHashTable* map, const int* key)
{
    return &GetNode(map, key)->tValue;
}
''' % dict(va=va, nodesize=nodesize, members=members, growdecl=growdecl, growcode=growcode)
open('/home/claude/iblis-2r/work/%s/candidate.cpp' % va, 'w').write(src)
