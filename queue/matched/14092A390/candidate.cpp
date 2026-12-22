#include <new>
struct Element_14092A390
{
    void* pData[2];                 // 0x00
};

struct Table_14092A390
{
    float fMaxLoad = 1.0f;          // 0x00
    void* p08 = nullptr;
    void* p10 = nullptr;
    void* p18 = nullptr;
    void* p20 = nullptr;
    void* p28 = nullptr;
    void* p30 = nullptr;
    void* p38 = nullptr;
    void* p40 = nullptr;
    void* p48 = nullptr;
    void* p50 = nullptr;
};

struct Object_14092A390
{

    Element_14092A390 aItems[4];    // 0x00
    Table_14092A390 tTable;         // 0x40
};

void* sub_00000001403264A0(void* pElement);   // 0x00000001403264A0

// Constructs the four elements and the empty table behind them.
// 0x000000014092A390
Object_14092A390* sub_000000014092A390(Object_14092A390* pObject)
{
    struct { unsigned long long n; } tCount = { 4 };
    struct { Element_14092A390* p; } tElement = { pObject->aItems };
    while (tCount.n--)
    {
        sub_00000001403264A0(tElement.p);
        tElement.p++;
    }
    ::new (&pObject->tTable) Table_14092A390;
    return pObject;
}
