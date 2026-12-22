// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SmallVector_14059B180
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set when the buffer is not owned

    void Assign(const SmallVector_14059B180* pOther);   // 0x00000001401EBDB0
};

struct Object_14059E620;
Object_14059E620* sub_000000014059E620(Object_14059E620* pThis, Object_14059E620* pOther);   // 0x000000014059E620

struct alignas(16) Block_14059B180
{
    unsigned long long a[10];
};

struct Entry_14059B180
{
    Block_14059B180 tHead;                  // 0x00
    SmallVector_14059B180 tList;            // 0x50
    void* aInline[1];                       // 0x68
    void* p70;                              // 0x70
    unsigned char n78;                      // 0x78
    unsigned char n79;                      // 0x79

    Entry_14059B180(Entry_14059B180&& t) : tHead(t.tHead)
    {
        tList.pData = aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000001;
        tList.Assign(&t.tList);
        p70 = t.p70;
        n78 = t.n78;
        n79 = t.n79;
    }
    ~Entry_14059B180()
    {
        if (tList.nCapacity >= 0)
        {
            void* pData = tList.pData;
            sub_0000000140BB4BD0()->Free(pData);
            tList.pData = nullptr;
        }
    }
};

struct Owner_14059B180
{
    char unk0x00[0x38];
    Entry_14059B180* pBegin;                // 0x38
    Entry_14059B180* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014059B180
void Owner_14059B180::RemoveAt(unsigned long long nIndex)
{
    Entry_14059B180 tLast(static_cast<Entry_14059B180&&>(pEnd[-1]));
    sub_000000014059E620((Object_14059E620*)&pBegin[nIndex], (Object_14059E620*)&tLast);
    pEnd[-1].~Entry_14059B180();
    --pEnd;
}
