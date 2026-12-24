struct Message_140BDD750;
typedef void (*MessageFn_140BDD750)(Message_140BDD750* pThis);
struct MessageVtbl_140BDD750
{
    void* apSlots[3];
    MessageFn_140BDD750 Clear;       // 0x18
};

struct Message_0000000141157160
{
    void MergeFrom(const Message_0000000141157160& from);   // 0x0000000141157160
};

struct Message_140BDD750
{
    const MessageVtbl_140BDD750* pVtbl;     // 0x00
    unsigned char pad08[0x38];
    unsigned long long nKey;                // 0x40
    unsigned char pad48[0x10];

    Message_140BDD750& operator=(const Message_140BDD750& tFrom)
    {
        if (&tFrom != this)
        {
            pVtbl->Clear(this);
            reinterpret_cast<Message_0000000141157160*>(this)->MergeFrom(reinterpret_cast<const Message_0000000141157160&>(tFrom));
        }
        return *this;
    }
};

struct Less_140BDD750
{
    bool operator()(const Message_140BDD750& a, const Message_140BDD750& b) const { return a.nKey > b.nKey; }
};

// Heap sift-down (std adjust-heap) over 0x58-byte messages ordered by their key at +0x40, smallest on top.
// 0x0000000140BDD750
void sub_0000000140BDD750(Message_140BDD750* pFirst, long long nHole, long long nBottom, Message_140BDD750&& tValue, Less_140BDD750 tLess)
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
