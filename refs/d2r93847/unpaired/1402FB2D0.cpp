// 0x00000001402FB2D0  DATATBLS_LoadCodeTxt
// D2R's out-of-line row loader template, called from DATATBLS_LoadSomeTxts 0x14030D600 (8 calls, StorePage, ElemTypes, ...).
// The rows vector is filled through a blz::function row callback (tag 1; 0x1402FE2F0 hands out the 16-byte
// functor: captured &rows, then the vtable), compiled with a 4-byte record and returned by value (moved
// into the result, rows freed). The same template, inlined with its result move-assigned, is the second
// loader flavour (MonType 0x14039BD70 and its family).
using Size = unsigned long long;

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2BinFieldStrc
{
    const char* szFieldName;
    int nFieldType;
    int nFieldLength;
    Size nFieldOffset;
    void* pLinkField;
};

struct D2TxtRowVector;
void sub_0000000140309500_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140309500

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
    __forceinline D2TxtRowVector(D2TxtRowVector&& tOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_0000000140309500_MoveFrom(this, &tOther);
    }
    __forceinline ~D2TxtRowVector()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            pData = nullptr;
        }
    }
};

struct D2TxtRowCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

void* D2TxtRowCallback_Allocate(D2TxtRowCallback* pCallback, Size nSize, Size nAlign, bool bInline);   // 0x00000001402FE2F0
extern const void* const g_0000000141CFAD70[];   // 0x0000000141CFAD70

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback);


// 0x00000001402FB2D0
D2TxtRowVector DATATBLS_LoadCodeTxt(unsigned char nDataSet, const char* szName, D2BinFieldStrc* pFields, const char* szFile, const char* szTable)
{
    D2TxtRowVector tRows;
    D2TxtRowCallback tCallback;
    tCallback.nTaggedObject = 1;
    void** pFunctor = static_cast<void**>(D2TxtRowCallback_Allocate(&tCallback, 0x10, 8, true));
    pFunctor[1] = &tRows;
    pFunctor[0] = const_cast<void**>(g_0000000141CFAD70);
    DATATBLS_CompileTxt(nDataSet, szName, szFile, szTable, pFields, 4, &tCallback);
    return static_cast<D2TxtRowVector&&>(tRows);
}
