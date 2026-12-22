struct Allocator_140CCA950
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_0000000141796C30[];   // 0x0000000141796C30
void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140CCA950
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

    void InitDataFirst()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_140CCA950
{
    const void* pVtbl;
    char unk0x008[0x168 - 0x8];
    String_140CCA950 t168;                  // 0x168
    String_140CCA950 t190;                  // 0x190
    String_140CCA950 t1B8;                  // 0x1B8
    int n1E0;                               // 0x1E0
    int n1E4;                               // 0x1E4
    void* p1E8;                             // 0x1E8
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
};
#pragma pack(pop)

inline Object_140CCA950* Construct_140CCA950(Object_140CCA950* pThis, void* pFirst, void* pSecond)
{
    sub_000000014066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141796C30;
    pThis->t168.Init();
    pThis->t190.InitDataFirst();
    pThis->t1B8.InitDataFirst();
    pThis->n1E0 = 130;
    pThis->n1E4 = 1;
    pThis->p1E8 = 0;
    pThis->p1F0 = 0;
    pThis->p1F8 = 0;
    return pThis;
}

// Allocates the 0x200-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CCA950
Object_140CCA950* sub_0000000140CCA950(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CCA950*>(g_0000000141A87F18)->Alloc(0x200, 4);
    return pMemory ? Construct_140CCA950((Object_140CCA950*)pMemory, pFirst, pSecond) : 0;
}
