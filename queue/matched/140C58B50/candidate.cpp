struct Message_140C58B50;
typedef void (*MessageFn_140C58B50)(Message_140C58B50* pThis);
struct MessageVtbl_140C58B50
{
    void* apSlots[3];
    MessageFn_140C58B50 Clear;       // 0x18
};

struct Message_00000001411DB9A0
{
    void MergeFrom(const Message_00000001411DB9A0& from);   // 0x00000001411DB9A0
};

struct Message_140C58B50
{
    const MessageVtbl_140C58B50* pVtbl;     // 0x00
    unsigned char pad08[0x38];
    unsigned long long nKey;                // 0x40
    unsigned char pad48[0x10];

    Message_140C58B50& operator=(const Message_140C58B50& tFrom)
    {
        if (&tFrom != this)
        {
            pVtbl->Clear(this);
            reinterpret_cast<Message_00000001411DB9A0*>(this)->MergeFrom(reinterpret_cast<const Message_00000001411DB9A0&>(tFrom));
        }
        return *this;
    }
};

struct Less_140C58B50
{
    bool operator()(const Message_140C58B50& a, const Message_140C58B50& b) const { return a.nKey > b.nKey; }
};

// Heap sift-down (std adjust-heap) over 0x58-byte messages ordered by their key at +0x40, smallest on top.
// 0x0000000140C58B50
void sub_0000000140C58B50(Message_140C58B50* pFirst, long long nHole, long long nBottom, Message_140C58B50&& tValue, Less_140C58B50 tLess)
{
    const long long nTop = nHole;
    long long nChild = 2 * nHole + 2;
    while (nChild < nBottom)
    {
        if (tLess(pFirst[nChild], pFirst[nChild - 1]))
            --nChild;
        pFirst[nHole] = pFirst[nChild];
        nHole = nChild;
        nChild = 2 * nChild + 2;
    }
    if (nChild == nBottom)
    {
        pFirst[nHole] = pFirst[nChild - 1];
        nHole = nChild - 1;
    }
    while (nHole > nTop)
    {
        const long long nParent = (nHole - 1) >> 1;
        if (!tLess(pFirst[nParent], tValue))
            break;
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
}
