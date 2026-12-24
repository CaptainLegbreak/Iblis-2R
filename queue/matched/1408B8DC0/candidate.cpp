#include <new>
struct Element_1408B8DC0
{
    void* pData[2];                 // 0x00
};

struct Table_1408B8DC0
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

struct Object_1408B8DC0
{

    Element_1408B8DC0 aItems[4];    // 0x00
    Table_1408B8DC0 tTable;         // 0x40
};

void* sub_00000001402DCFB0(void* pElement);   // 0x00000001402DCFB0

// Constructs the four elements and the empty table behind them.
// 0x00000001408B8DC0
Object_1408B8DC0* sub_00000001408B8DC0(Object_1408B8DC0* pObject)
{
    struct { unsigned long long n; } tCount = { 4 };
    struct { Element_1408B8DC0* p; } tElement = { pObject->aItems };
    while (tCount.n--)
    {
        sub_00000001402DCFB0(tElement.p);
        tElement.p++;
    }
    ::new (&pObject->tTable) Table_1408B8DC0;
    return pObject;
}
