struct Message_140C58B50;
typedef void (*MessageFn_140C58B50)(Message_140C58B50* pThis);
struct MessageVtbl_140C58B50
{
    void* apSlots[3];
    MessageFn_140C58B50 Clear;       // 0x18
};

struct Message_140C587F0;
void sub_00000001411DB9A0(Message_140C587F0* pThis, const Message_140C587F0* pFrom);   // 0x00000001411DB9A0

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
            sub_00000001411DB9A0(reinterpret_cast<Message_140C587F0*>(this), reinterpret_cast<const Message_140C587F0*>(&tFrom));
        }
        return *this;
    }
};

static __forceinline bool Greater(const Message_140C58B50& a, const Message_140C58B50& b)
{
    return a.nKey > b.nKey;
}

// Heap sift-down (std adjust-heap) over 0x58-byte messages ordered by their key at +0x40, smallest on top.
// 0x0000000140C58B50
void sub_0000000140C58B50(Message_140C58B50* pFirst, long long nHole, long long nBottom, Message_140C58B50& tValue)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (Greater(pFirst[nIdx], pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    if (nIdx == nBottom)
    {
        pFirst[nHole] = pFirst[nBottom - 1];
        nHole = nBottom - 1;
    }
    for (long long nParent = (nHole - 1) >> 1; nTop < nHole && Greater(pFirst[nParent], tValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
}
