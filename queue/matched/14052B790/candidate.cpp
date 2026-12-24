// Removes the element at an index by moving the last element into its place and dropping the last one.
struct Array_1405343B0;
void sub_00000001405343B0(Array_1405343B0* pThis, Array_1405343B0* pFrom);   // 0x00000001405343B0
struct Array_140534320;
void sub_0000000140534320(Array_140534320* pArray);   // 0x0000000140534320

struct Item_14052B790
{
    long long aData[0x30 / 8];
};

struct List_14052B790
{
    Item_14052B790* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    Item_14052B790 aInline[8];              // 0x18

    List_14052B790(List_14052B790&& t)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = (long long)0x8000000000000008ull;
        sub_00000001405343B0((Array_1405343B0*)this, (Array_1405343B0*)&t);
    }
    List_14052B790& operator=(List_14052B790&& t)
    {
        if (this != &t)
        {
            sub_0000000140534320((Array_140534320*)this);
            sub_00000001405343B0((Array_1405343B0*)this, (Array_1405343B0*)&t);
        }
        return *this;
    }
    ~List_14052B790() { sub_0000000140534320((Array_140534320*)this); }
};

struct Entry_14052B790
{
    List_14052B790 tList;                   // 0x000
    long long n198;                         // 0x198

    Entry_14052B790(Entry_14052B790&& t) = default;
    Entry_14052B790& operator=(Entry_14052B790&& t) = default;
};

struct Owner_14052B790
{
    char unk0x00[0x38];
    Entry_14052B790* pBegin;                // 0x38
    Entry_14052B790* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014052B790
void Owner_14052B790::RemoveAt(unsigned long long nIndex)
{
    Entry_14052B790 tLast(static_cast<Entry_14052B790&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14052B790&&>(tLast);
    pEnd[-1].~Entry_14052B790();
    --pEnd;
}
