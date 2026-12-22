// Removes the element at an index by moving the last element into its place and dropping the last one.
struct Element_1406045A0;
void sub_00000001405A2CE0(Element_1406045A0* pDest, Element_1406045A0* pSource);   // 0x00000001405A2CE0
struct Array_1405A2C50;
void sub_00000001405A2C50(Array_1405A2C50* pArray);   // 0x00000001405A2C50

struct Item_14059A0C0
{
    long long aData[0x30 / 8];
};

struct List_14059A0C0
{
    Item_14059A0C0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    Item_14059A0C0 aInline[8];              // 0x18

    List_14059A0C0(List_14059A0C0&& t)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = (long long)0x8000000000000008ull;
        sub_00000001405A2CE0((Element_1406045A0*)this, (Element_1406045A0*)&t);
    }
    List_14059A0C0& operator=(List_14059A0C0&& t)
    {
        if (this != &t)
        {
            sub_00000001405A2C50((Array_1405A2C50*)this);
            sub_00000001405A2CE0((Element_1406045A0*)this, (Element_1406045A0*)&t);
        }
        return *this;
    }
    ~List_14059A0C0() { sub_00000001405A2C50((Array_1405A2C50*)this); }
};

struct Entry_14059A0C0
{
    List_14059A0C0 tList;                   // 0x000
    long long n198;                         // 0x198

    Entry_14059A0C0(Entry_14059A0C0&& t) = default;
    Entry_14059A0C0& operator=(Entry_14059A0C0&& t) = default;
};

struct Owner_14059A0C0
{
    char unk0x00[0x38];
    Entry_14059A0C0* pBegin;                // 0x38
    Entry_14059A0C0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014059A0C0
void Owner_14059A0C0::RemoveAt(unsigned long long nIndex)
{
    Entry_14059A0C0 tLast(static_cast<Entry_14059A0C0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14059A0C0&&>(tLast);
    pEnd[-1].~Entry_14059A0C0();
    --pEnd;
}
