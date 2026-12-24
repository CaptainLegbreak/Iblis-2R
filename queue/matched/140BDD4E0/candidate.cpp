struct MessageVtbl_140BDD3F0;
extern const MessageVtbl_140BDD3F0 g_00000001416E8508;   // 0x00000001416E8508
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* p0);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

struct Message_0000000141157160;
typedef void (*MessageFn_140BDD3F0)(Message_0000000141157160* pThis);
struct MessageVtbl_140BDD3F0
{
    void* apSlots[3];
    MessageFn_140BDD3F0 Clear;       // 0x18
};

struct Message_0000000141157160
{
    __forceinline Message_0000000141157160(const Message_0000000141157160& from);
    __forceinline ~Message_0000000141157160();
    __forceinline Message_0000000141157160& operator=(const Message_0000000141157160& from);
    void MergeFrom(const Message_0000000141157160& from);   // 0x0000000141157160
    const MessageVtbl_140BDD3F0* pVtbl;     // 0x00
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


static __forceinline void CopyFrom(Message_0000000141157160* pThis, const Message_0000000141157160* pFrom)
{
    if (pFrom == pThis)
        return;
    pThis->pVtbl->Clear(pThis);
    pThis->MergeFrom(*(const Message_0000000141157160*)pFrom);
}

__forceinline Message_0000000141157160::Message_0000000141157160(const Message_0000000141157160& from)
{
    pVtbl = &g_00000001416E8508;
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
__forceinline Message_0000000141157160::~Message_0000000141157160()
{
    pVtbl = &g_00000001416E8508;
    sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(aRepeated));
    sub_0000000140A02FE0(&nMetadata);
}
__forceinline Message_0000000141157160& Message_0000000141157160::operator=(const Message_0000000141157160& from)
{
    CopyFrom(this, &from);
    return *this;
}
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}
};
void sub_0000000140BDD750(Message_0000000141157160* pFirst, long long nHole, long long nCount, Message_0000000141157160&& tValue, Less tLess);   // 0x0000000140BDD750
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
            sub_0000000140BDD750(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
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
        sub_0000000140BDD750(pFirst, 0, pLast - pFirst, static_cast<T&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x0000000140BDD4E0
void sub_0000000140BDD4E0(Message_0000000141157160* pFirst, Message_0000000141157160* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
