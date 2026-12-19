// A generated protobuf message of 0x20 bytes (its MergeFrom is 0x141175800).
class Message_0000000141175800
{
public:
    virtual ~Message_0000000141175800();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800

    Message_0000000141175800& operator=(const Message_0000000141175800& from)
    {
        if (&from != this)
        {
            Clear();
            MergeFrom(from);
        }
        return *this;
    }

    char pad08[0x18];
};

struct MessageVector_140C4FFB0
{
    Message_0000000141175800* pData;        // 0x00
    unsigned long long nSize;               // 0x08
};

// Erases one message: assigns each later one down a slot, destroys the last, and returns the position.
// 0x0000000140C4FFB0
Message_0000000141175800* sub_0000000140C4FFB0(MessageVector_140C4FFB0* pThis, Message_0000000141175800* pWhere)
{
    Message_0000000141175800* pOut = pWhere;
    Message_0000000141175800* pEnd = pThis->pData + pThis->nSize;
    for (Message_0000000141175800* pIn = pWhere + 1; pIn != pEnd; ++pIn, ++pOut)
        *pOut = *pIn;
    Message_0000000141175800* pLast = pThis->pData + pThis->nSize;
    for (Message_0000000141175800* p = pOut; p != pLast; ++p)
        p->~Message_0000000141175800();
    --pThis->nSize;
    return pWhere;
}
