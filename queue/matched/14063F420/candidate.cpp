struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140481200
{
    char data[1];
};

void sub_0000000140481200(Object_140481200* pThis);   // 0x0000000140481200

struct Elem_14063F420
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10
    char unk0x18[0x18];
    Object_140481200 tMember;               // 0x30
    char unk0x31[0x107];
};

// Destroys the 0x158-byte elements in [pFirst, pLast): the member at +0x30, then the owned buffer when its capacity is not negative.
// 0x000000014063F420
void sub_000000014063F420(Elem_14063F420* pFirst, Elem_14063F420* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_0000000140481200(&pFirst->tMember);
        if (pFirst->nCapacity >= 0)
        {
            void* pData = pFirst->pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
}
