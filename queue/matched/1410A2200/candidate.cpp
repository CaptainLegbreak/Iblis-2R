// Erases one element from an array of 0x68-byte polymorphic elements: moves each later element down one place,
// destroys what is left at the end and shrinks the count.
struct Message_000000014111BC80;
struct Message_000000014111BC80
{
    void MergeFrom(const Message_000000014111BC80& from);   // 0x000000014111BC80
    virtual ~Message_000000014111BC80();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    char aUnk08[0x60];

    Message_000000014111BC80& operator=(Message_000000014111BC80&& tOther)
    {
        if (&tOther != this)
        {
            Clear();
            this->MergeFrom(*(const Message_000000014111BC80*)(&tOther));
        }
        return *this;
    }
};
struct Owner_1410A2200
{
    char aUnk00[0xB0];
    Message_000000014111BC80* pElements;           // 0xB0
    unsigned long long nElements;           // 0xB8
};
// 0x00000001410A2200
void sub_00000001410A2200(Owner_1410A2200* pThis, Message_000000014111BC80** ppWhere)
{
    Message_000000014111BC80* pDest = *ppWhere;
    Message_000000014111BC80* pEnd = pThis->pElements + pThis->nElements;
    for (Message_000000014111BC80* pNext = pDest + 1; pNext != pEnd; ++pNext)
    {
        *pDest = static_cast<Message_000000014111BC80&&>(*pNext);
        pDest = pNext;
    }
    for (Message_000000014111BC80* pLast = pThis->pElements + pThis->nElements; pDest != pLast; ++pDest)
        pDest->~Message_000000014111BC80();
    --pThis->nElements;
}
