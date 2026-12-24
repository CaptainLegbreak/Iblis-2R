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
void sub_0000000140BDD3F0(Message_0000000141157160* pThis, Message_0000000141157160* pOther);   // 0x0000000140BDD3F0
inline void Swap(Message_0000000141157160& tLeft, Message_0000000141157160& tRight) { sub_0000000140BDD3F0(&tLeft, &tRight); }
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}

    bool operator()(const Message_0000000141157160& tLeft, const Message_0000000141157160& tRight) const { return tLeft.nUnk40 > tRight.nUnk40; }
};
Message_0000000141157160* sub_0000000140BDD270(Message_0000000141157160* pFirst, Message_0000000141157160* pLast, Less tLess);   // 0x0000000140BDD270
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_0000000140BDD4E0(Message_0000000141157160* pFirst, Message_0000000141157160* pLast, Less tLess);   // 0x0000000140BDD4E0
template<class T> inline T* Next(T*& p)
{
    T* const pOld = p;
    ++p;
    return pOld;
}
template<class T, class L> inline void InsertionSort(T* pFirst, T* pLast, L tLess)
{
    if (pLast > pFirst)
    {
        for (T* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            T* pHole = pNext;
            const T tValue = *pNext;
            if (pHole != pFirst)
            {
                // The value's key is read once: the link knew that copying a message leaves it alone.
                const unsigned long long nKey = tValue.nUnk40;
                do
                {
                    if (!(nKey > pHole[-1].nUnk40))
                        break;
                    *pHole = pHole[-1];
                    --pHole;
                } while (pHole != pFirst);
            }
            while (false)
            {
                *pHole = pHole[-1];
                --pHole;
            }
            *pHole = tValue;
        }
    }
}


// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x0000000140BDCF90
void sub_0000000140BDCF90(Message_0000000141157160* pFirst, Message_0000000141157160* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Message_0000000141157160* const pPivot = pLast - 1;
        Message_0000000141157160* pLeft = pFirst;
        Message_0000000141157160* pRight = pPivot;
        Message_0000000141157160* pLeftEqual = pFirst;
        Message_0000000141157160* pRightEqual = pPivot;
        Swap(*sub_0000000140BDD270(pFirst, pLast, tLess), *pPivot);
        for (;;)
        {
            while (tLess(*pLeft, *pPivot))
                ++pLeft;
            do
            {
                --pRight;
            } while (tLess(*pPivot, *pRight) && pRight != pFirst);
            if (pLeft >= pRight)
                break;
            Swap(*pLeft, *pRight);
            if (!tLess(*pLeft, *pPivot) && !tLess(*pPivot, *pLeft))
                Swap(*Next(pLeftEqual), *pLeft);
            if (!tLess(*pPivot, *pRight) && !tLess(*pRight, *pPivot))
                Swap(*pRight, *--pRightEqual);
            ++pLeft;
        }
        Swap(*pLeft, *pPivot);
        Message_0000000141157160* pBack = pLeft - 1;
        ++pLeft;
        for (Message_0000000141157160* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Message_0000000141157160* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140BDCF90(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140BDD4E0(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
