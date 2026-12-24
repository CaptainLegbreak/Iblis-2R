// iblis: std:c++17
// adds an entry for this key unless there is one already
#include <new>
struct IMemory_140893500
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140893500* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Resource_1408DDF30
{
    void Release();   // 0x00000001408DDF30
};
struct Resource_1408869A0
{
    void Release();   // 0x00000001408869A0
};
struct Part_140893500
{
    void* p = nullptr;                      // 0x00

    __forceinline ~Part_140893500() { if (p) static_cast<Resource_1408DDF30*>(p)->Release(); }
};
struct Whole_140893500
{
    void* p = nullptr;                      // 0x00

    __forceinline ~Whole_140893500() { if (p) static_cast<Resource_1408869A0*>(p)->Release(); }
};
struct Text_140893500
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08

    __forceinline Text_140893500() {}
    ~Text_140893500();   // 0x00000001404DCC80
};
struct __declspec(align(16)) Item_140893500
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
    Text_140893500 t10;                             // 0x10
    void* p20 = nullptr;                    // 0x20
    void* p28 = nullptr;                    // 0x28
    int n30 = -1;                           // 0x30
    unsigned int n34 = 0x811C9DC5;          // 0x34
    unsigned int n38 = 0x811C9DC5;          // 0x38
    unsigned int n3C = 0x811C9DC5;          // 0x3C
    Part_140893500 t40;                             // 0x40
    Part_140893500 t48;                             // 0x48
    Whole_140893500 t50;                            // 0x50
    float f58 = 1.0f;                       // 0x58
    float f5C = 0.0f;                       // 0x5C
    bool b60 = true;                        // 0x60
    bool b61 = false;                       // 0x61
    int nKey;                               // 0x64
    bool b68 = true;                        // 0x68
    bool b69 = true;                        // 0x69

    __forceinline Item_140893500(int n) : nKey(n) {}
    Item_140893500(Item_140893500&& t);   // 0x00000001408874B0
    void sub_00000001408878A0();   // 0x00000001408878A0
    __forceinline ~Item_140893500() { sub_00000001408878A0(); }
};
void sub_0000000140174360(Item_140893500* pFirst, Item_140893500* pLast);   // 0x0000000140174360
// iblis: differs the same function, seen through the types this unit names

struct Vector_140893500
{
    Item_140893500* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_140893500* p, Item_140893500* pEnd, Item_140893500* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140893500(static_cast<Item_140893500&&>(*p));
    }
    __forceinline Item_140893500* begin() { return pData; }
    __forceinline Item_140893500* end() { return pData + nSize; }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140893500* const pNew = static_cast<Item_140893500*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140893500), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_0000000140174360(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add(Item_140893500&& t);
};

__forceinline void Vector_140893500::Add(Item_140893500&& t)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140893500* const pTo = pData + nSize;
    new (pTo) Item_140893500(static_cast<Item_140893500&&>(t));
    ++nSize;
}

struct Owner_140893500
{
    char a00[0x78];                         // 0x00
    Vector_140893500 tList;                               // 0x78

    void Add(const int& nKey);
};

// 0x0000000140893500
void Owner_140893500::Add(const int& nKey)
{
    for (Item_140893500& r : tList)
        if (r.nKey == nKey)
            return;
    tList.Add(Item_140893500(nKey));
}
