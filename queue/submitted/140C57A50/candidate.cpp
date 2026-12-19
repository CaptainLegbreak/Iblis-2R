struct Message_00000001411765B0
{
    virtual ~Message_00000001411765B0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0

    Message_00000001411765B0& operator=(const Message_00000001411765B0& from)
    {
        if (&from != this)
        {
            Clear();
            MergeFrom(from);
        }
        return *this;
    }

    char _unk0x08[0x20];
};

struct Vector_140C57A50
{
    Message_00000001411765B0* pData;    // 0x00
    unsigned long long nCount;          // 0x08

    Message_00000001411765B0* begin() { return pData; }
    Message_00000001411765B0* end() { return pData + nCount; }

    Message_00000001411765B0* Erase(Message_00000001411765B0* pPos);
};

// Removes one message: copies the later ones down, destroys the last one and shrinks the count.
// 0x0000000140C57A50
Message_00000001411765B0* Vector_140C57A50::Erase(Message_00000001411765B0* pPos)
{
    Message_00000001411765B0* pTo = pPos;
    for (Message_00000001411765B0* pFrom = pPos + 1, *pEnd = end(); pFrom != pEnd; ++pFrom)
    {
        *pTo = *pFrom;
        pTo = pFrom;
    }
    for (Message_00000001411765B0* p = pTo, *pEnd = end(); p != pEnd; ++p)
        p->~Message_00000001411765B0();
    --nCount;
    return pPos;
}
