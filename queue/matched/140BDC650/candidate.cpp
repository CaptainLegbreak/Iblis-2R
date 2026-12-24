struct Message_00000001410F2100
{
    virtual ~Message_00000001410F2100();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100

    Message_00000001410F2100& operator=(const Message_00000001410F2100& from)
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

struct Vector_140BDC650
{
    Message_00000001410F2100* pData;    // 0x00
    unsigned long long nCount;          // 0x08

    Message_00000001410F2100* begin() { return pData; }
    Message_00000001410F2100* end() { return pData + nCount; }

    Message_00000001410F2100* Erase(Message_00000001410F2100* pPos);
};

// Removes one message: copies the later ones down, destroys the last one and shrinks the count.
// 0x0000000140BDC650
Message_00000001410F2100* Vector_140BDC650::Erase(Message_00000001410F2100* pPos)
{
    Message_00000001410F2100* pTo = pPos;
    for (Message_00000001410F2100* pFrom = pPos + 1, *pEnd = end(); pFrom != pEnd; ++pFrom)
    {
        *pTo = *pFrom;
        pTo = pFrom;
    }
    for (Message_00000001410F2100* p = pTo, *pEnd = end(); p != pEnd; ++p)
        p->~Message_00000001410F2100();
    --nCount;
    return pPos;
}
