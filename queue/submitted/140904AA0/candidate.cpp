// iblis: std:c++17
// adds an entry for this key unless there is one already
#include <new>
struct IMemory_140904AA0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140904AA0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Resource_14094F860
{
    void Release();   // 0x000000014094F860
};
struct Resource_1408F7D90
{
    void Release();   // 0x00000001408F7D90
};
struct Part_140904AA0
{
    void* p = nullptr;                      // 0x00

    __forceinline ~Part_140904AA0() { if (p) static_cast<Resource_14094F860*>(p)->Release(); }
};
struct Whole_140904AA0
{
    void* p = nullptr;                      // 0x00

    __forceinline ~Whole_140904AA0() { if (p) static_cast<Resource_1408F7D90*>(p)->Release(); }
};
struct Text_140904AA0
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08

    __forceinline Text_140904AA0() {}
    ~Text_140904AA0();   // 0x000000014054B4E0
};
struct __declspec(align(16)) Item_140904AA0
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
    Text_140904AA0 t10;                             // 0x10
    void* p20 = nullptr;                    // 0x20
    void* p28 = nullptr;                    // 0x28
    int n30 = -1;                           // 0x30
    unsigned int n34 = 0x811C9DC5;          // 0x34
    unsigned int n38 = 0x811C9DC5;          // 0x38
    unsigned int n3C = 0x811C9DC5;          // 0x3C
    Part_140904AA0 t40;                             // 0x40
    Part_140904AA0 t48;                             // 0x48
    Whole_140904AA0 t50;                            // 0x50
    float f58 = 1.0f;                       // 0x58
    float f5C = 0.0f;                       // 0x5C
    bool b60 = true;                        // 0x60
    bool b61 = false;                       // 0x61
    int nKey;                               // 0x64
    bool b68 = true;                        // 0x68
    bool b69 = true;                        // 0x69

    __forceinline Item_140904AA0(int n) : nKey(n) {}
    Item_140904AA0(Item_140904AA0&& t);   // 0x00000001408F88A0
    void sub_00000001408F8C90();   // 0x00000001408F8C90
    __forceinline ~Item_140904AA0() { sub_00000001408F8C90(); }
};
void sub_00000001401B1CB0(Item_140904AA0* pFirst, Item_140904AA0* pLast);   // 0x00000001401B1CB0
// iblis: differs the same function, seen through the types this unit names

struct Vector_140904AA0
{
    Item_140904AA0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_140904AA0* p, Item_140904AA0* pEnd, Item_140904AA0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140904AA0(static_cast<Item_140904AA0&&>(*p));
    }
    __forceinline Item_140904AA0* begin() { return pData; }
    __forceinline Item_140904AA0* end() { return pData + nSize; }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140904AA0* const pNew = static_cast<Item_140904AA0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_140904AA0), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001401B1CB0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add(Item_140904AA0&& t);
};

__forceinline void Vector_140904AA0::Add(Item_140904AA0&& t)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140904AA0* const pTo = pData + nSize;
    new (pTo) Item_140904AA0(static_cast<Item_140904AA0&&>(t));
    ++nSize;
}

struct Owner_140904AA0
{
    char a00[0x78];                         // 0x00
    Vector_140904AA0 tList;                               // 0x78

    void Add(const int& nKey);
};

// 0x0000000140904AA0
void Owner_140904AA0::Add(const int& nKey)
{
    for (Item_140904AA0& r : tList)
        if (r.nKey == nKey)
            return;
    tList.Add(Item_140904AA0(nKey));
}
