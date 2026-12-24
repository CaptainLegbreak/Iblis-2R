// iblis: std:c++17
#include <cstring>
struct D2Buffer140951F70Strc
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[8];                    // 0x18
    D2Buffer140951F70Strc();   // 0x0000000140951F70
};
struct Bucket_14094E950
{
    D2Buffer140951F70Strc tBuffer;      // 0x00
    char aPad20[0x18];
};
struct Table_14094E950
{
    void* aFirst[3];                    // 0x00
    void* aSecond[3];                   // 0x18
    Bucket_14094E950 aBuckets[3];       // 0x30
    void* aThird[3];                    // 0xD8
    Table_14094E950();   // 0x000000014094E950
};

struct Entry_140280AE0;
struct Array_1402811F0;
void sub_00000001402811F0(Array_1402811F0* pList, void* const& pEntry);   // 0x00000001402811F0

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Result_14095E860
{
    void* p;
    Result_14095E860(const Result_14095E860&);
};
struct Interface_141C1C470
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfA0(); virtual void vfA8(); virtual void vfB0(); virtual void vfB8();
    virtual void vfC0(); virtual void vfC8(); virtual void vfD0(); virtual void vfD8();
    virtual void vfE0();
    virtual Result_14095E860 CreateHandle(void* pContext, Entry_140280AE0** ppHandle);   // 0xE8
};
extern Interface_141C1C470* g_0000000141C1C470;   // 0x0000000141C1C470

struct Base_1409574F0
{
    Base_1409574F0();   // 0x00000001409574F0
    virtual void Destroy();   // 0x0000000140952DC0
    char padBase[0x1B8];
};

struct Pools_14095E860 : Base_1409574F0
{
    void* aClear[6];                   // 0x1C0
    Entry_140280AE0* aHandles[3];       // 0x1F0
    Bucket_14094E950 aPools[3];         // 0x208
    Table_14094E950 tTable1;            // 0x2B0
    Table_14094E950 tTable2;            // 0x3A0
    bool bReady;                        // 0x490

    Pools_14095E860();
    void Destroy() override;            // 0x000000014095E9A0

    void InitHandle(int nIndex)
    {
        void* pContext = reinterpret_cast<char*>(sub_00000001407EA880()) + 0x1C8;
        g_0000000141C1C470->CreateHandle(pContext, &aHandles[nIndex]);
    }

    void InitPool(int nIndex)
    {
        for (int j = 0; j < 4; ++j) {
            Entry_140280AE0* pHandle;
            Interface_141C1C470* pService = g_0000000141C1C470;
            pService->CreateHandle(reinterpret_cast<char*>(sub_00000001407EA880()) + 0x1C8, &pHandle);
            sub_00000001402811F0(reinterpret_cast<Array_1402811F0*>(&aPools[nIndex]), reinterpret_cast<void* const&>(pHandle));
        }
    }
};

// 0x000000014095E860
Pools_14095E860::Pools_14095E860()
    : bReady(true)
{
    for (unsigned int i = 0; i < 3; ++i)
        InitHandle(i);
    memset(aClear, 0, sizeof(aClear));
    for (unsigned int i = 0; i < 3; ++i)
        InitPool(i);
}
