// ICU's uhash.cpp: _uhash_create with _uhash_init and the memory functions inlined.
typedef void* (*sub_0000000140AEDEC0_AllocFn)(void* pContext, unsigned long long nSize);
extern sub_0000000140AEDEC0_AllocFn g_0000000141F68440;   // 0x0000000141F68440
typedef void (*FreeFn140AF0C60)(void* pContext, void* pBlock);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs malloc: it takes the size and returns the block
void free();   // 0x000000014157AA04

inline void* uprv_malloc(unsigned long long s)
{
    if (s > 0)
    {
        if (g_0000000141F68440)
            return g_0000000141F68440(g_0000000141F68450, s);
        else
            return sub_0000000141585E48(s);
    }
    else
        return (void*)g_00000001416EC0E8;
}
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
struct UHashElement;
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

static inline UHashtable* _uhash_init(UHashtable* result, void* keyHash, void* keyComp, void* valueComp, int primeIndex, UErrorCode* status)
{
    if (U_FAILURE(*status))
        return nullptr;
    result->keyHasher = keyHash;
    result->keyComparator = keyComp;
    result->valueComparator = valueComp;
    result->keyDeleter = nullptr;
    result->valueDeleter = nullptr;
    result->allocated = false;
    result->lowWaterRatio = 0.0f;
    result->highWaterRatio = 0.5f;
    _uhash_allocate(result, primeIndex, status);
    if (U_FAILURE(*status))
        return nullptr;
    return result;
}

// 0x0000000141434CA0
UHashtable* _uhash_create(void* keyHash, void* keyComp, void* valueComp, int primeIndex, UErrorCode* status)
{
    if (U_FAILURE(*status))
        return nullptr;
    UHashtable* result = (UHashtable*)uprv_malloc(sizeof(UHashtable));
    if (result == nullptr)
    {
        *status = 7;                        // U_MEMORY_ALLOCATION_ERROR
        return nullptr;
    }
    _uhash_init(result, keyHash, keyComp, valueComp, primeIndex, status);
    result->allocated = true;
    if (U_FAILURE(*status))
    {
        uprv_free(result);
        return nullptr;
    }
    return result;
}
