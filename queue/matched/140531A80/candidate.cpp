// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1405487D0
{
    char aData[0x138];
};
void sub_00000001405487D0(Element_1405487D0* pBegin, Element_1405487D0* pEnd);   // 0x00000001405487D0

struct Array_140534E70
{
    Element_1405487D0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set when the buffer is not owned
};
struct Object_140533E80;
void sub_0000000140534E70(Array_140534E70* pThis, Array_140534E70* pOther);   // 0x0000000140534E70
Array_140534E70* sub_0000000140533E80(Array_140534E70* pThis, const Array_140534E70* pOther);   // 0x0000000140533E80

struct Entry_140531A80
{
    Array_140534E70 tList;                  // 0x000
    Element_1405487D0 aInline[2];           // 0x018
    bool bFlag;                             // 0x288

    Entry_140531A80(Entry_140531A80&& t)
    {
        tList.pData = aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000002;
        sub_0000000140534E70(&tList, &t.tList);
        bFlag = t.bFlag;
    }
    ~Entry_140531A80()
    {
        sub_00000001405487D0(tList.pData, tList.pData + tList.nSize);
        if (tList.nCapacity >= 0)
        {
            void* pData = tList.pData;
            sub_0000000140B3AC60()->Free(pData);
            tList.pData = nullptr;
        }
    }
};

struct Owner_140531A80
{
    char unk0x00[0x38];
    Entry_140531A80* pBegin;                // 0x38
    Entry_140531A80* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140531A80
void Owner_140531A80::RemoveAt(unsigned long long nIndex)
{
    Entry_140531A80 tLast(static_cast<Entry_140531A80&&>(pEnd[-1]));
    ((Object_140533E80*)sub_0000000140533E80((Array_140534E70*)((Object_140533E80*)&pBegin[nIndex]), (const Array_140534E70*)((const Object_140533E80*)&tLast)));
    pEnd[-1].~Entry_140531A80();
    --pEnd;
}
