#include <new>

struct Record_140993270
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    void* p10 = nullptr;                        // 0x10
    void* p18 = nullptr;                        // 0x18
    void* p20;                                  // 0x20
    void* p28;                                  // 0x28
    void* p30 = nullptr;                        // 0x30
    void* p38 = nullptr;                        // 0x38
    void* p40 = nullptr;                        // 0x40
    void* p48 = nullptr;                        // 0x48
    void* p50 = nullptr;                        // 0x50
    void* p58 = nullptr;                        // 0x58
    void* p60;                                  // 0x60
    int n68;                                    // 0x68
    short n6C = 0;                              // 0x6C
    int n70 = -1;                               // 0x70
    int n74 = 1;                                // 0x74
    int n78 = 1;                                // 0x78
    int n7C;                                    // 0x7C
    long long n80 = 1;                          // 0x80
    void* p88;                                  // 0x88
    void* p90;                                  // 0x90
    void* p98;                                  // 0x98
    void* pA0;                                  // 0xA0
    unsigned char nA8 = 0xF;                    // 0xA8
};
static_assert(sizeof(Record_140993270) == 0xB0, "size");

struct Array_140993270
{
    Record_140993270* pData;                    // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_0000000140993320(Array_140993270* pArray, unsigned long long nCapacity);   // 0x0000000140993320

// Appends a default record to the array, growing it by one when full, and returns it.
// 0x0000000140993270
Record_140993270* sub_0000000140993270(Array_140993270* pArray)
{
    if (pArray->nCount == pArray->nCapacity)
        sub_0000000140993320(pArray, pArray->nCapacity + 1);
    Record_140993270* pRecord = new (&pArray->pData[pArray->nCount]) Record_140993270();
    ++pArray->nCount;
    return pRecord;
}
