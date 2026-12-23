import sys
va, g = sys.argv[1], sys.argv[2]
src = '''struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: a capacity with its top bit set marks the string's own inline buffer, otherwise the data is
// on the heap.
struct String_%(va)s
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    ~String_%(va)s()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct HashNode_%(va)s {
    HashNode_%(va)s* pNext;    // 0x00
    String_%(va)s tKey;        // 0x08
};

struct HashTable_%(va)s {
    unsigned long long nBuckets;            // 0x00
    HashNode_%(va)s** ppBuckets;   // 0x08
    unsigned long long nCount;              // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                HashNode_%(va)s* pNode = ppBuckets[i];
                while (pNode)
                {
                    HashNode_%(va)s* pNext = pNode->pNext;
                    pNode->tKey.~String_%(va)s();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern HashTable_%(va)s g_%(g)s;   // 0x%(g)s

// Empties a global string-keyed table: frees every node and its key, and clears the buckets (the bucket array stays).
// 0x0000000%(va)s
void sub_0000000%(va)s()
{
    g_%(g)s.Clear();
}
''' % dict(va=va, g=g)
open('/home/claude/iblis-2r/work/%s/candidate.cpp' % va, 'w').write(src)
