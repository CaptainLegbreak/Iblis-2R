struct Allocator_1401F2A10
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_00000001417214C8[];   // 0x00000001417214C8
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* sub_00000001401F2220(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401F2220
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_1401F2A10
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x158 - 0x8];
    int n158;                               // 0x158
    int n15C;                               // 0x15C
    int n160;                               // 0x160
    float f164;                             // 0x164
    int n168;                               // 0x168
    int a16C[1];                            // 0x16C
    float f170;                             // 0x170
    float f174;                             // 0x174
    int n178;                               // 0x178
    int a17C[1];                            // 0x17C
    float f180;                             // 0x180
    int n184;                               // 0x184
    void* p188;                             // 0x188
    bool b190;                              // 0x190
    char unk0x191[0x194 - 0x191];
    int n194;                               // 0x194
    void* p198;                             // 0x198
    float f1A0;                             // 0x1A0
    char unk0x1A4[0x1A8 - 0x1A4];
};
#pragma pack(pop)

inline Object_1401F2A10* Construct_1401F2A10(Object_1401F2A10* pThis, void* pFirst, void* pSecond)
{
    sub_00000001401F2220(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001417214C8;
    pThis->n158 = 50;
    pThis->n15C = 25;
    pThis->n160 = 0;
    pThis->f164 = 0.5f;
    pThis->n168 = 0;
    memset(pThis->a16C, 0, sizeof(pThis->a16C));
    pThis->f170 = 0.75f;
    pThis->f174 = 0.75f;
    pThis->n178 = 0;
    memset(pThis->a17C, 0, sizeof(pThis->a17C));
    pThis->f180 = 1.0f;
    pThis->n184 = 0;
    pThis->p188 = 0;
    pThis->b190 = false;
    pThis->n194 = 0;
    pThis->p198 = 0;
    pThis->f1A0 = 1.0f;
    return pThis;
}

// Allocates the 0x1A8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401F2A10
Object_1401F2A10* sub_00000001401F2A10(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401F2A10*>((char*)&g_0000000141A87F18)->Alloc(0x1A8, 4);
    return pMemory ? Construct_1401F2A10((Object_1401F2A10*)pMemory, pFirst, pSecond) : 0;
}
