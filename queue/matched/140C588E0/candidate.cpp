struct MessageVtbl_140C587F0;
extern const MessageVtbl_140C587F0 g_00000001417D5930;   // 0x00000001417D5930
struct Array_140724520;
void sub_0000000140724520(Array_140724520* p0);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

struct Message_00000001411DB9A0;
typedef void (*MessageFn_140C587F0)(Message_00000001411DB9A0* pThis);
struct MessageVtbl_140C587F0
{
    void* apSlots[3];
    MessageFn_140C587F0 Clear;       // 0x18
};

struct Message_00000001411DB9A0
{
    __forceinline Message_00000001411DB9A0(const Message_00000001411DB9A0& from);
    __forceinline ~Message_00000001411DB9A0();
    __forceinline Message_00000001411DB9A0& operator=(const Message_00000001411DB9A0& from);
    void MergeFrom(const Message_00000001411DB9A0& from);   // 0x00000001411DB9A0
    const MessageVtbl_140C587F0* pVtbl;     // 0x00
    unsigned long long nMetadata;           // 0x08
    unsigned long long nUnk10;              // 0x10
    unsigned long long nUnk18;              // 0x18
    unsigned long long aRepeated[2];        // 0x20
    int nUnk30;                             // 0x30
    unsigned long long nUnk38;              // 0x38
    unsigned long long nUnk40;              // 0x40
    unsigned long long nUnk48;              // 0x48
    int nUnk50;                             // 0x50
};


static __forceinline void CopyFrom(Message_00000001411DB9A0* pThis, const Message_00000001411DB9A0* pFrom)
{
    if (pFrom == pThis)
        return;
    pThis->pVtbl->Clear(pThis);
    pThis->MergeFrom(*(const Message_00000001411DB9A0*)pFrom);
}

__forceinline Message_00000001411DB9A0::Message_00000001411DB9A0(const Message_00000001411DB9A0& from)
{
    pVtbl = &g_00000001417D5930;
    nMetadata = 0;
    aRepeated[0] = 0;
    aRepeated[1] = 0;
    nUnk30 = 0;
    nUnk10 = 0;
    nUnk18 = 0;
    nUnk50 = 0;
    nUnk38 = 0;
    nUnk40 = 0;
    nUnk48 = 0;
    MergeFrom(from);
}
__forceinline Message_00000001411DB9A0::~Message_00000001411DB9A0()
{
    pVtbl = &g_00000001417D5930;
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(aRepeated));
    sub_0000000140A7CCF0(&nMetadata);
}
__forceinline Message_00000001411DB9A0& Message_00000001411DB9A0::operator=(const Message_00000001411DB9A0& from)
{
    CopyFrom(this, &from);
    return *this;
}
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}
};
void sub_0000000140C58B50(Message_00000001411DB9A0* pFirst, long long nHole, long long nCount, Message_00000001411DB9A0&& tValue, Less tLess);   // 0x0000000140C58B50
// iblis: differs the same function under this sort's names for its entry and its comparison
template<class T, class L> __forceinline void MakeHeap(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        long long nHole = (nCount >> 1) - 1;
        for (;;)
        {
            T tValue(static_cast<T&&>(pFirst[nHole]));
            sub_0000000140C58B50(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
            if (nHole == 0)
                break;
            --nHole;
        }
    }
}
template<class T, class L> __forceinline void SortHeap(T* pFirst, T* pLast, L tLess)
{
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(static_cast<T&&>(*pLast));
        *pLast = static_cast<T&&>(*pFirst);
        sub_0000000140C58B50(pFirst, 0, pLast - pFirst, static_cast<T&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x0000000140C588E0
void sub_0000000140C588E0(Message_00000001411DB9A0* pFirst, Message_00000001411DB9A0* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
