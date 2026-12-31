// Clears an object: the table at its start and the member at +0x48 are cleared by their own functions, then two
// arrays (of 0x38-byte and of 0x78-byte entries) destroy their entries, free their storage and drop to empty.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140F414F0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Table_140FF6AD0;
struct Owner_140FF6AD0
{
    void* p;
};
Owner_140FF6AD0 sub_0000000140FF6AD0(Table_140FF6AD0* __restrict pThis);   // 0x0000000140FF6AD0
struct Object_140FF7000;
void sub_0000000140FF7000(Object_140FF7000* pThis);   // 0x0000000140FF7000
struct Array_140E89B70;
void sub_0000000140E89B70(Array_140E89B70* self);   // 0x0000000140E89B70
struct Array_140F42540;
void sub_0000000140F42540(Array_140F42540* self);   // 0x0000000140F42540

struct Block_140F414F0
{
    void* pData;

    ~Block_140F414F0()
    {
        if (pData)
        {
            FreeMemory_140F414F0(pData);
            pData = nullptr;
        }
    }
};
// An empty block, returned by value.
inline Block_140F414F0 EmptyBlock_140F414F0()
{
    Block_140F414F0 t;
    return t;
}

struct Small_140F414F0
{
    void* p00;                              // 0x00
    Block_140F414F0 tBlock = EmptyBlock_140F414F0();   // 0x08
    char pad10[0x10];
    struct Inner { char a[0x18]; ~Inner() { sub_0000000140E89B70((Array_140E89B70*)this); } } tInner;   // 0x20
};
struct Large_140F414F0
{
    void* p00;                              // 0x00
    Block_140F414F0 tBlock;                 // 0x08
    char pad10[0x50];
    struct Inner { char a[0x18]; ~Inner() { sub_0000000140F42540((Array_140F42540*)this); } } tInner;   // 0x60
};

template <class T>
struct Array_140F414F0
{
    T* pData;
    unsigned int nCount;
    unsigned int nCapacity;

    __forceinline void Clear()
    {
        unsigned int n = nCount;
        T* pFirst = pData;
        unsigned long long nEnd = n;
        for (long long i = -(int)n; i < 0; ++i)
            pFirst[nEnd + i].~T();
        nCount = 0;
        if (pData)
        {
            FreeMemory_140F414F0(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }
};

struct Object_140F414F0
{
    char tTable[0x38];                              // 0x00
    Array_140F414F0<Small_140F414F0> tSmall;        // 0x38
    char tMember[0x78];                             // 0x48
    Array_140F414F0<Large_140F414F0> tLarge;        // 0xC0

    void Clear();
};

// 0x0000000140F414F0
void Object_140F414F0::Clear()
{
    sub_0000000140FF6AD0((Table_140FF6AD0*)tTable);
    sub_0000000140FF7000((Object_140FF7000*)tMember);
    tSmall.Clear();
    tLarge.Clear();
}
