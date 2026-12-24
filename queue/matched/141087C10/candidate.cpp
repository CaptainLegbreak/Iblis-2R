// A generated protobuf message of 0x50 bytes (its MergeFrom is 0x141126600).
class Message_0000000141126600
{
public:
    virtual ~Message_0000000141126600();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_0000000141126600& from);   // 0x0000000141126600

    Message_0000000141126600& operator=(const Message_0000000141126600& from)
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

struct MessageVector_141087C10
{
    Message_0000000141126600* pData;        // 0x00
    unsigned long long nSize;               // 0x08
};

// Erases one message: assigns each later one down a slot, destroys the last, and returns the position.
// 0x0000000141087C10
Message_0000000141126600* sub_0000000141087C10(MessageVector_141087C10* pThis, Message_0000000141126600* pWhere)
{
    Message_0000000141126600* pOut = pWhere;
    Message_0000000141126600* pEnd = pThis->pData + pThis->nSize;
    for (Message_0000000141126600* pIn = pWhere + 1; pIn != pEnd; ++pIn, ++pOut)
        *pOut = *pIn;
    Message_0000000141126600* pLast = pThis->pData + pThis->nSize;
    for (Message_0000000141126600* p = pOut; p != pLast; ++p)
        p->~Message_0000000141126600();
    --pThis->nSize;
    return pWhere;
}
