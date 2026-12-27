extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct IAllocator_140605050
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the constructor, called here as a function that gives the object back
extern const char g_00000001416AA158[];   // 0x00000001416AA158
struct Part_140C56DC0
{
    void Clear() { p00 = 0; p08 = 0; p10 = 0; }
    void* p00; void* p08; void* p10;
};
#pragma pack(push, 4)
struct Object_140C56DC0
{
    const void* pVtbl;                      // 0x000
    char aPad[0x168 - 0x8];
    Part_140C56DC0 t168;                    // 0x168
    Part_140C56DC0 t180;                    // 0x180
    bool b198;                              // 0x198
    bool b199;                              // 0x199
    char aPad19A[0x6];
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
};
#pragma pack(pop)
inline Object_140C56DC0* Construct_140C56DC0(Object_140C56DC0* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->t180.Clear();
    pThis->pVtbl = g_00000001416AA158;
    pThis->t168.p00 = 0;
    pThis->t168.p08 = 0;
    pThis->t168.p10 = 0;
    pThis->b198 = false;
    pThis->b199 = true;
    memset(&pThis->p1A0, 0, 8);
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    return pThis;
}

// 0x0000000140C56DC0
Object_140C56DC0* sub_0000000140C56DC0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140605050*>((char*)&g_0000000141998D18)->Alloc(0x1B8, 4);
    return pMemory ? Construct_140C56DC0((Object_140C56DC0*)pMemory, pFirst, pSecond) : 0;
}
