// Clears an object: the table at its start and the member at +0x48 are cleared by their own functions, then two
// arrays (of 0x38-byte and of 0x78-byte entries) destroy their entries, free their storage and drop to empty.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140FC57C0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Table_14107ADA0;
struct Owner_14107ADA0
{
    void* p;
};
Owner_14107ADA0 sub_000000014107ADA0(Table_14107ADA0* __restrict pThis);   // 0x000000014107ADA0
struct Object_14107B2D0;
void sub_000000014107B2D0(Object_14107B2D0* pThis);   // 0x000000014107B2D0
struct Array_140F0DEA0;
void sub_0000000140F0DEA0(Array_140F0DEA0* self);   // 0x0000000140F0DEA0
struct Array_140FC6810;
void sub_0000000140FC6810(Array_140FC6810* self);   // 0x0000000140FC6810

struct Block_140FC57C0
{
    void* pData;

    ~Block_140FC57C0()
    {
        if (pData)
        {
            FreeMemory_140FC57C0(pData);
            pData = nullptr;
        }
    }
};
struct Small_140FC57C0
{
    void* p00;                              // 0x00
    Block_140FC57C0 tBlock;                 // 0x08
    char pad10[0x10];
    struct Inner { char a[0x18]; ~Inner() { sub_0000000140F0DEA0((Array_140F0DEA0*)this); } } tInner;   // 0x20
};
struct Large_140FC57C0
{
    void* p00;                              // 0x00
    Block_140FC57C0 tBlock;                 // 0x08
    char pad10[0x50];
    struct Inner { char a[0x18]; ~Inner() { sub_0000000140FC6810((Array_140FC6810*)this); } } tInner;   // 0x60
};

template <class T>
struct Array_140FC57C0
{
    T* pData;
    unsigned int nCount;
    unsigned int nCapacity;

    __forceinline void Clear()
    {
        unsigned int n = nCount;
        T* pEnd = pData + n;
        for (long long i = -(int)n; i < 0; ++i)
            pEnd[i].~T();
        nCount = 0;
        if (pData)
        {
            FreeMemory_140FC57C0(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }
};

struct Object_140FC57C0
{
    char tTable[0x38];                              // 0x00
    Array_140FC57C0<Small_140FC57C0> tSmall;        // 0x38
    char tMember[0x78];                             // 0x48
    Array_140FC57C0<Large_140FC57C0> tLarge;        // 0xC0

    void Clear();
};

// 0x0000000140FC57C0
void Object_140FC57C0::Clear()
{
    sub_000000014107ADA0((Table_14107ADA0*)tTable);
    sub_000000014107B2D0((Object_14107B2D0*)tMember);
    tSmall.Clear();
    tLarge.Clear();
}
