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

struct Element_1405B72A0
{
    char aData[0x138];
};
void sub_00000001405B72A0(Element_1405B72A0* pBegin, Element_1405B72A0* pEnd);   // 0x00000001405B72A0

struct Array_1405A37A0
{
    Element_1405B72A0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set when the buffer is not owned
};
struct Object_1405A27B0;
void sub_00000001405A37A0(Array_1405A37A0* pThis, Array_1405A37A0* pOther);   // 0x00000001405A37A0
Array_1405A37A0* sub_00000001405A27B0(Array_1405A37A0* pThis, const Array_1405A37A0* pOther);   // 0x00000001405A27B0

struct Entry_1405A03B0
{
    Array_1405A37A0 tList;                  // 0x000
    Element_1405B72A0 aInline[2];           // 0x018
    bool bFlag;                             // 0x288

    Entry_1405A03B0(Entry_1405A03B0&& t)
    {
        tList.pData = aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000002;
        sub_00000001405A37A0(&tList, &t.tList);
        bFlag = t.bFlag;
    }
    ~Entry_1405A03B0()
    {
        sub_00000001405B72A0(tList.pData, tList.pData + tList.nSize);
        if (tList.nCapacity >= 0)
        {
            void* pData = tList.pData;
            sub_0000000140BB4BD0()->Free(pData);
            tList.pData = nullptr;
        }
    }
};

struct Owner_1405A03B0
{
    char unk0x00[0x38];
    Entry_1405A03B0* pBegin;                // 0x38
    Entry_1405A03B0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x00000001405A03B0
void Owner_1405A03B0::RemoveAt(unsigned long long nIndex)
{
    Entry_1405A03B0 tLast(static_cast<Entry_1405A03B0&&>(pEnd[-1]));
    ((Object_1405A27B0*)sub_00000001405A27B0((Array_1405A37A0*)((Object_1405A27B0*)&pBegin[nIndex]), (const Array_1405A37A0*)((const Object_1405A27B0*)&tLast)));
    pEnd[-1].~Entry_1405A03B0();
    --pEnd;
}
