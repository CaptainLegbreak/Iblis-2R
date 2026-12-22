// Allocates the 0x1C0-byte widget from the shared allocator, runs the base constructor with the two arguments, then
// sets the derived class's vtable and its fields (scales 1.0 and 2.0, a 6,000,000,000 limit, a count of 1). Null
// when the allocation fails.
struct Allocator_14018B820
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_0000000141741278[];   // 0x0000000141741278
void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

#pragma pack(push, 4)
struct Object_140691850
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    float f170;                             // 0x170
    float f174;                             // 0x174
    int n178;                               // 0x178
    char unk0x17C[0x180 - 0x17C];
    void* p180;                             // 0x180
    long long n188;                         // 0x188
    long long n190;                         // 0x190
    char unk0x198[0x1B8 - 0x198];
    int n1B8;                               // 0x1B8
    char unk0x1BC[0x1C0 - 0x1BC];
};
#pragma pack(pop)

inline Object_140691850* Construct_140691850(Object_140691850* pThis, void* pFirst, void* pSecond)
{
    sub_000000014066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141741278;
    pThis->p168 = 0;
    pThis->p180 = 0;
    pThis->n1B8 = 0;
    pThis->n178 = 0;
    pThis->f170 = 1.0f;
    pThis->f174 = 2.0f;
    pThis->n188 = 6000000000ll;
    pThis->n190 = 1;
    return pThis;
}

// 0x0000000140691850
Object_140691850* sub_0000000140691850(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14018B820*>(g_0000000141A87F18)->Alloc(0x1C0, 4);
    return pMemory ? Construct_140691850((Object_140691850*)pMemory, pFirst, pSecond) : 0;
}
