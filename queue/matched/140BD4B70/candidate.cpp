// A generated protobuf message of 0x20 bytes (its MergeFrom is 0x1410F1350).
class Message_00000001410F1350
{
public:
    virtual ~Message_00000001410F1350();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350

    Message_00000001410F1350& operator=(const Message_00000001410F1350& from)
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

struct MessageVector_140BD4B70
{
    Message_00000001410F1350* pData;        // 0x00
    unsigned long long nSize;               // 0x08
};

// Erases one message: assigns each later one down a slot, destroys the last, and returns the position.
// 0x0000000140BD4B70
Message_00000001410F1350* sub_0000000140BD4B70(MessageVector_140BD4B70* pThis, Message_00000001410F1350* pWhere)
{
    Message_00000001410F1350* pOut = pWhere;
    Message_00000001410F1350* pEnd = pThis->pData + pThis->nSize;
    for (Message_00000001410F1350* pIn = pWhere + 1; pIn != pEnd; ++pIn, ++pOut)
        *pOut = *pIn;
    Message_00000001410F1350* pLast = pThis->pData + pThis->nSize;
    for (Message_00000001410F1350* p = pOut; p != pLast; ++p)
        p->~Message_00000001410F1350();
    --pThis->nSize;
    return pWhere;
}
