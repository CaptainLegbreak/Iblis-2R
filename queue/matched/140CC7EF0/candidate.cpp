struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141796AA8[];   // 0x0000000141796AA8
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
struct Object_140CC7EF0
{
    const void* pVtbl;
    char aPad08[0x8C - 0x08];
    bool b8C;
    char aPad8D[0x168 - 0x8D];
    void* p168; void* p170; void* p178; void* p180; void* p188; void* p190; void* p198; void* p1A0; void* p1A8; void* p1B0; void* p1B8;
    // an empty hash table: its bucket count, buckets, size and maximum load factor
    unsigned long long nBucketCount1C0;
    void* pBuckets1C8;
    unsigned long long nSize1D0;
    float fMaxLoadFactor1D8;
};
inline Object_140CC7EF0* Construct_140CC7EF0(Object_140CC7EF0* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141796AA8;
    pThis->b8C = true;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->p1A0 = 0;
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    pThis->p1B8 = 0;
    pThis->nBucketCount1C0 = 8;
    pThis->nSize1D0 = 0;
    pThis->pBuckets1C8 = 0;
    pThis->fMaxLoadFactor1D8 = 1.0f;
    return pThis;
}
// 0x0000000140CC7EF0
Object_140CC7EF0* sub_0000000140CC7EF0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(0x1E0, 4);
    return pMemory ? Construct_140CC7EF0((Object_140CC7EF0*)pMemory, pFirst, pSecond) : 0;
}
