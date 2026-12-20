// ICU's _uhash_allocate (common/uhash.cpp): sizes the table from the prime list, allocates the elements with
// uprv_malloc, marks every slot empty and sets the low and high water marks.
typedef void* (*sub_0000000140AEDEC0_AllocFn)(void* pContext, unsigned long long nSize);
extern sub_0000000140AEDEC0_AllocFn g_0000000141F68440;   // 0x0000000141F68440
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8

void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

// ICU's PRIMES table
extern const int g_000000014170A610[];   // 0x000000014170A610

#define HASH_EMPTY ((int)0x80000001)
#define U_MEMORY_ALLOCATION_ERROR 7

// uprv_malloc: a zero-size request returns the shared empty block.
inline void* uprv_malloc_141434BB0(unsigned long long s)
{
    if (s > 0)
    {
        if (g_0000000141F68440)
            return g_0000000141F68440(g_0000000141F68450, s);
        return sub_0000000141585E48(s);
    }
    return (void*)g_00000001416EC0E8;
}

union UHashTok
{
    void* pointer;
    int integer;
};

struct UHashElement
{
    int hashcode;                           // 0x00
    UHashTok value;                         // 0x08
    UHashTok key;                           // 0x10
};

struct UHashtable
{
    UHashElement* elements;                 // 0x00
    char unk0x08[0x30 - 0x08];
    int count;                              // 0x30
    int length;                             // 0x34
    int highWaterMark;                      // 0x38
    int lowWaterMark;                       // 0x3C
    float highWaterRatio;                   // 0x40
    float lowWaterRatio;                    // 0x44
    signed char primeIndex;                 // 0x48
};

// 0x0000000141434BB0
void _uhash_allocate(UHashtable* hash, int primeIndex, int* status)
{
    UHashElement *p, *limit;
    UHashTok emptytok;
    if (*status > 0)
        return;
    hash->primeIndex = (signed char)primeIndex;
    hash->length = g_000000014170A610[primeIndex];
    p = hash->elements = (UHashElement*)uprv_malloc_141434BB0(sizeof(UHashElement) * hash->length);
    if (hash->elements == nullptr)
    {
        *status = U_MEMORY_ALLOCATION_ERROR;
        return;
    }
    emptytok.pointer = nullptr;
    emptytok.integer = 0;
    limit = p + hash->length;
    while (p < limit)
    {
        p->key = emptytok;
        p->value = emptytok;
        p->hashcode = HASH_EMPTY;
        ++p;
    }
    hash->count = 0;
    hash->lowWaterMark = (int)(hash->length * hash->lowWaterRatio);
    hash->highWaterMark = (int)(hash->length * hash->highWaterRatio);
}

