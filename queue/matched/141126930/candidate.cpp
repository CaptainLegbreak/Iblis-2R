// Erases one element from an array of 0x68-byte polymorphic elements: moves each later element down one place,
// destroys what is left at the end and shrinks the count.
struct Message_00000001411A0340;
struct Message_00000001411A0340
{
    void MergeFrom(const Message_00000001411A0340& from);   // 0x00000001411A0340
    virtual ~Message_00000001411A0340();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    char aUnk08[0x60];

    Message_00000001411A0340& operator=(Message_00000001411A0340&& tOther)
    {
        if (&tOther != this)
        {
            Clear();
            this->MergeFrom(*(const Message_00000001411A0340*)(&tOther));
        }
        return *this;
    }
};
struct Owner_141126930
{
    char aUnk00[0xB0];
    Message_00000001411A0340* pElements;           // 0xB0
    unsigned long long nElements;           // 0xB8
};
// 0x0000000141126930
void sub_0000000141126930(Owner_141126930* pThis, Message_00000001411A0340** ppWhere)
{
    Message_00000001411A0340* pDest = *ppWhere;
    Message_00000001411A0340* pEnd = pThis->pElements + pThis->nElements;
    for (Message_00000001411A0340* pNext = pDest + 1; pNext != pEnd; ++pNext)
    {
        *pDest = static_cast<Message_00000001411A0340&&>(*pNext);
        pDest = pNext;
    }
    for (Message_00000001411A0340* pLast = pThis->pElements + pThis->nElements; pDest != pLast; ++pDest)
        pDest->~Message_00000001411A0340();
    --pThis->nElements;
}
