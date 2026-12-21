// A generated protobuf message of 0x50 bytes (its MergeFrom is 0x1411AACC0).
class Message_00000001411AACC0
{
public:
    virtual ~Message_00000001411AACC0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_00000001411AACC0& from);   // 0x00000001411AACC0

    Message_00000001411AACC0& operator=(const Message_00000001411AACC0& from)
    {
        if (&from != this)
        {
            Clear();
            MergeFrom(from);
        }
        return *this;
    }

    char pad08[0x48];
};

struct MessageVector_14110BFD0
{
    Message_00000001411AACC0* pData;        // 0x00
    unsigned long long nSize;               // 0x08
};

// Erases one message: assigns each later one down a slot, destroys the last, and returns the position.
// 0x000000014110BFD0
Message_00000001411AACC0* sub_000000014110BFD0(MessageVector_14110BFD0* pThis, Message_00000001411AACC0* pWhere)
{
    Message_00000001411AACC0* pOut = pWhere;
    Message_00000001411AACC0* pEnd = pThis->pData + pThis->nSize;
    for (Message_00000001411AACC0* pIn = pWhere + 1; pIn != pEnd; ++pIn, ++pOut)
        *pOut = *pIn;
    Message_00000001411AACC0* pLast = pThis->pData + pThis->nSize;
    for (Message_00000001411AACC0* p = pOut; p != pLast; ++p)
        p->~Message_00000001411AACC0();
    --pThis->nSize;
    return pWhere;
}
