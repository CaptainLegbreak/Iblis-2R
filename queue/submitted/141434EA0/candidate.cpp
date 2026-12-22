// ICU's uhash.cpp: _uhash_rehash with uprv_free inlined.
typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void free();   // 0x000000014157AA04

inline void uprv_free(void* buffer)
{
    if (buffer != g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, buffer);
        else
            ((void (*)(void*))free)(buffer);
    }
}

typedef int UErrorCode;
#define U_FAILURE(x) ((x) > 0)
union UHashTok { void* pointer; int integer; };
struct UHashElement
{
    int hashcode;                           // 0x00
    UHashTok value;                         // 0x08
    UHashTok key;                           // 0x10
};
struct UHashtable
{
    UHashElement* elements;                 // 0x00
    void* keyHasher;                        // 0x08
    void* keyComparator;                    // 0x10
    void* valueComparator;                  // 0x18
    void* keyDeleter;                       // 0x20
    void* valueDeleter;                     // 0x28
    int count;                              // 0x30
    int length;                             // 0x34
    int highWaterMark;                      // 0x38
    int lowWaterMark;                       // 0x3C
    float highWaterRatio;                   // 0x40
    float lowWaterRatio;                    // 0x44
    signed char primeIndex;                 // 0x48
    signed char allocated;                  // 0x49
};
void _uhash_allocate(UHashtable* hash, int primeIndex, int* status);   // 0x0000000141434BB0

UHashElement* sub_0000000141434DA0(const UHashtable* hash, UHashTok key, int hashcode);   // 0x0000000141434DA0
// iblis: differs the key goes by value in ICU's UHashTok union, which this function reads whole from the old element

// 0x0000000141434EA0
void _uhash_rehash(UHashtable* hash, int* status)
{
    UHashElement* old = hash->elements;
    int oldLength = hash->length;
    int newPrimeIndex = hash->primeIndex;
    int i;

    if (hash->count > hash->highWaterMark)
    {
        if (++newPrimeIndex >= 28)
            return;
    }
    else if (hash->count < hash->lowWaterMark)
    {
        if (--newPrimeIndex < 0)
            return;
    }
    else
        return;

    _uhash_allocate(hash, newPrimeIndex, status);

    if (U_FAILURE(*status))
    {
        hash->elements = old;
        hash->length = oldLength;
        return;
    }

    for (i = oldLength - 1; i >= 0; --i)
    {
        if (!(old[i].hashcode < 0))
        {
            UHashElement* e = sub_0000000141434DA0(hash, old[i].key, old[i].hashcode);
            e->key = old[i].key;
            e->value = old[i].value;
            e->hashcode = old[i].hashcode;
            ++hash->count;
        }
    }

    uprv_free(old);
}
