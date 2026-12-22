// iblis: std:c++17
#include <cstring>
struct D2Buffer1409C4BC0Strc
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[8];                    // 0x18
    D2Buffer1409C4BC0Strc();   // 0x00000001409C4BC0
};
struct Bucket_1409C15A0
{
    D2Buffer1409C4BC0Strc tBuffer;      // 0x00
    char aPad20[0x18];
};
struct Table_1409C15A0
{
    void* aFirst[3];                    // 0x00
    void* aSecond[3];                   // 0x18
    Bucket_1409C15A0 aBuckets[3];       // 0x30
    void* aThird[3];                    // 0xD8
    Table_1409C15A0();   // 0x00000001409C15A0
};

struct Entry_1402C9FC0;
struct Array_1402CA6E0;
void sub_00000001402CA6E0(Array_1402CA6E0* pList, void* const& pEntry);   // 0x00000001402CA6E0

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Result_1409D1470
{
    void* p;
    Result_1409D1470(const Result_1409D1470&);
};
struct Interface_141D0B640
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfA0(); virtual void vfA8(); virtual void vfB0(); virtual void vfB8();
    virtual void vfC0(); virtual void vfC8(); virtual void vfD0(); virtual void vfD8();
    virtual void vfE0();
    virtual Result_1409D1470 CreateHandle(void* pContext, Entry_1402C9FC0** ppHandle);   // 0xE8
};
extern Interface_141D0B640* g_0000000141D0B640;   // 0x0000000141D0B640

struct Base_1409CA100
{
    Base_1409CA100();   // 0x00000001409CA100
    virtual void Destroy();   // 0x00000001409C59D0
    char padBase[0x1B8];
};

struct Pools_1409D1470 : Base_1409CA100
{
    void* aClear[6];                   // 0x1C0
    Entry_1402C9FC0* aHandles[3];       // 0x1F0
    Bucket_1409C15A0 aPools[3];         // 0x208
    Table_1409C15A0 tTable1;            // 0x2B0
    Table_1409C15A0 tTable2;            // 0x3A0
    bool bReady;                        // 0x490

    Pools_1409D1470();
    void Destroy() override;            // 0x00000001409D15B0

    void InitHandle(int nIndex)
    {
        void* pContext = reinterpret_cast<char*>(sub_000000014085BA30()) + 0x1E0;
        g_0000000141D0B640->CreateHandle(pContext, &aHandles[nIndex]);
    }

    void InitPool(int nIndex)
    {
        for (int j = 0; j < 4; ++j) {
            Entry_1402C9FC0* pHandle;
            Interface_141D0B640* pService = g_0000000141D0B640;
            pService->CreateHandle(reinterpret_cast<char*>(sub_000000014085BA30()) + 0x1E0, &pHandle);
            sub_00000001402CA6E0(reinterpret_cast<Array_1402CA6E0*>(&aPools[nIndex]), reinterpret_cast<void* const&>(pHandle));
        }
    }
};

// 0x00000001409D1470
Pools_1409D1470::Pools_1409D1470()
    : bReady(true)
{
    for (unsigned int i = 0; i < 3; ++i)
        InitHandle(i);
    memset(aClear, 0, sizeof(aClear));
    for (unsigned int i = 0; i < 3; ++i)
        InitPool(i);
}
