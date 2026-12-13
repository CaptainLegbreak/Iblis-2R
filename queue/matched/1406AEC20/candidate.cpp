struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Member_1406AEC20
{
    char data[1];
};

void sub_000000014008B440(Member_1406AEC20* pMember);   // 0x000000014008B440

struct Elem_1406AEC20
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10
    char unk0x18[0x18];
    Member_1406AEC20 tMember;               // 0x30
    char unk0x31[0x127];
};

// Destroys the 0x158-byte elements in [pFirst, pLast): the member at +0x30, then the owned buffer when its capacity is not negative.
// 0x00000001406AEC20
void sub_00000001406AEC20(Elem_1406AEC20* pFirst, Elem_1406AEC20* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_000000014008B440(&pFirst->tMember);
        if (pFirst->nCapacity >= 0)
        {
            void* pData = pFirst->pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
}
