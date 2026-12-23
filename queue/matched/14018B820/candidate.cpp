struct Allocator_14018B820
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014171E240[];   // 0x000000014171E240
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_14018B820
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_14018B820
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    String_14018B820 t180;                  // 0x180
    String_14018B820 t1A8;                  // 0x1A8
};
#pragma pack(pop)

inline Object_14018B820* Construct_14018B820(Object_14018B820* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014171E240;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->t180.Init();
    pThis->t1A8.Init();
    return pThis;
}

// Allocates the 0x1D0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x000000014018B820
Object_14018B820* sub_000000014018B820(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14018B820*>((char*)&g_0000000141A87F18)->Alloc(0x1D0, 4);
    return pMemory ? Construct_14018B820((Object_14018B820*)pMemory, pFirst, pSecond) : 0;
}
