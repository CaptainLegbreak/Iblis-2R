// Swaps two records member by member.

struct Block50_140620250
{
    unsigned long long a[10];
};

struct BlockA0_140620250
{
    unsigned long long a[20];
};

struct Record_140620250
{
    Block50_140620250 tHead;     // 0x00
    void* pData;                 // 0x50
    unsigned short wFirst;       // 0x58
    unsigned short wSecond;      // 0x5A
    BlockA0_140620250 tBody;     // 0x60
};

template <class T>
__forceinline void Swap_140620250(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// 0x0000000140620250
void sub_0000000140620250(Record_140620250& a, Record_140620250& b)
{
    Swap_140620250(a.tHead, b.tHead);
    Swap_140620250(b.pData, a.pData);
    Swap_140620250(a.wFirst, b.wFirst);
    Swap_140620250(a.wSecond, b.wSecond);
    Swap_140620250(a.tBody, b.tBody);
}
