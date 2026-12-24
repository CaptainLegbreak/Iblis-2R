// Swaps two records member by member.

struct Block50_1405B0900
{
    unsigned long long a[10];
};

struct BlockA0_1405B0900
{
    unsigned long long a[20];
};

struct Record_1405B0900
{
    Block50_1405B0900 tHead;     // 0x00
    void* pData;                 // 0x50
    unsigned short wFirst;       // 0x58
    unsigned short wSecond;      // 0x5A
    BlockA0_1405B0900 tBody;     // 0x60
};

template <class T>
__forceinline void Swap_1405B0900(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// 0x00000001405B0900
void sub_00000001405B0900(Record_1405B0900& a, Record_1405B0900& b)
{
    Swap_1405B0900(a.tHead, b.tHead);
    Swap_1405B0900(b.pData, a.pData);
    Swap_1405B0900(a.wFirst, b.wFirst);
    Swap_1405B0900(a.wSecond, b.wSecond);
    Swap_1405B0900(a.tBody, b.tBody);
}
