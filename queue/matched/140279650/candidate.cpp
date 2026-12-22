#include <xmmintrin.h>
#include <intrin.h>
// non-original: a store or load written as an intrinsic, which the compiler moves less freely than a plain one
template<unsigned long long N> struct Raw_L;
template<> struct Raw_L<1> { typedef char T; static __forceinline void Put(volatile void* p, char v) { __iso_volatile_store8((volatile char*)p, v); } static __forceinline char Get(const volatile void* p) { return __iso_volatile_load8((const volatile char*)p); } };
template<> struct Raw_L<2> { typedef short T; static __forceinline void Put(volatile void* p, short v) { __iso_volatile_store16((volatile short*)p, v); } static __forceinline short Get(const volatile void* p) { return __iso_volatile_load16((const volatile short*)p); } };
template<> struct Raw_L<4> { typedef int T; static __forceinline void Put(volatile void* p, int v) { __iso_volatile_store32((volatile int*)p, v); } static __forceinline int Get(const volatile void* p) { return __iso_volatile_load32((const volatile int*)p); } };
template<> struct Raw_L<8> { typedef __int64 T; static __forceinline void Put(volatile void* p, __int64 v) { __iso_volatile_store64((volatile __int64*)p, v); } static __forceinline __int64 Get(const volatile void* p) { return __iso_volatile_load64((const volatile __int64*)p); } };
template<class D, class V> __forceinline void Put_L(D& d, V v) { D t = (D)v; Raw_L<sizeof(D)>::Put(&d, *(typename Raw_L<sizeof(D)>::T*)&t); }
template<class V> __forceinline void Put_L(float& d, V v) { _mm_store_ss(&d, _mm_set_ss((float)v)); }
template<class D> __forceinline D Get_L(const D& d) { typename Raw_L<sizeof(D)>::T t = Raw_L<sizeof(D)>::Get(&d); return *(D*)&t; }
__forceinline float Get_L(const float& d) { return _mm_cvtss_f32(_mm_load_ss(&d)); }
#include "D2Assert.h"

struct BitReader_1400FD2E0
{
    const void* pData;   // 0x00
    long long nBitCount; // 0x08
    long long nBitPos;   // 0x10
    long long nCache;    // 0x18
    int nCacheBits;      // 0x20
};

struct Table_1407D2F30;

struct D2DataTablesStrc
{
    unsigned char aUnk00[0x258];
    const Table_1407D2F30* pItemCodes; // 0x258
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables; // 0x00
    void* pUnused;                 // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

// Which item to make, and where.
struct ItemPlace_14032B810
{
    int nClassId;        // 0x00
    unsigned short nX;   // 0x04
    unsigned short nY;   // 0x06
    unsigned char nMode; // 0x08
    unsigned char aUnk09[3];
    unsigned int dwFlags;   // 0x0C
    unsigned char nPage;    // 0x10
    unsigned char nBodyLoc; // 0x11
    unsigned char aUnk12[2];
    int nSocketed; // 0x14
};

unsigned int sub_00000001407CD480(BitReader_1400FD2E0* pReader, int nBits); // 0x00000001407CD480
unsigned int sub_000000014026DB40(BitReader_1400FD2E0* pReader);            // 0x000000014026DB40
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey); // 0x00000001407D2F30

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline bool IsNew(int bSave, int nVersion)
{
    return bSave && (unsigned int)nVersion > 0x60;
}
inline int FindItemClass(unsigned char nVersion, unsigned int dwCode)
{
    return sub_00000001407D2F30(DATATBLS_GetDataTables(nVersion)->pItemCodes, dwCode);
}

inline int ReadSigned16(BitReader_1400FD2E0* pReader)
{
    int nValue = sub_00000001407CD480(pReader, 16);
    if (nValue & 0x8000)
        nValue |= 0xFFFF0000;
    return nValue;
}

// Reads where an item goes, its class and the number of items in its sockets from its packed form.
// 0x0000000140279650
int sub_0000000140279650(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_14032B810* pPlace, int nVersion)
{
    BitReader_1400FD2E0 tReader;
    tReader.pData = pData;
    tReader.nBitCount = nSize * 8;
    tReader.nBitPos = 0;
    tReader.nCache = 0;
    tReader.nCacheBits = 0;
    if (bSave && (unsigned int)nVersion <= 0x60 && ReadSigned16(&tReader) != 0x4D4A)
        return 0;
    const unsigned int dwFlags = sub_00000001407CD480(&tReader, 32);
    pPlace->dwFlags = dwFlags;
    sub_00000001407CD480(&tReader, bSave && (unsigned int)nVersion > 0x60 ? 3 : 10);
    pPlace->nMode = (unsigned char)sub_00000001407CD480(&tReader, 3);
    if (pPlace->nMode == 3 || pPlace->nMode == 5)
    {
        pPlace->nX = (unsigned short)sub_00000001407CD480(&tReader, 16);
        pPlace->nY = (unsigned short)sub_00000001407CD480(&tReader, 16);
    }
    else
    {
        pPlace->nBodyLoc = (unsigned char)sub_00000001407CD480(&tReader, 4);
        pPlace->nX = (unsigned short)sub_00000001407CD480(&tReader, 4);
        pPlace->nY = (unsigned short)sub_00000001407CD480(&tReader, 4);
        pPlace->nPage = (unsigned char)sub_00000001407CD480(&tReader, 3) - 1;
    }
    if (dwFlags & 0x10000)
        Put_L(pPlace->nClassId, FindItemClass(nTableVersion, ' rae'));
    else
    {
        unsigned int dwCode;
        if (bSave && (unsigned int)nVersion > 0x60)
            dwCode = sub_000000014026DB40(&tReader);
        else
        {
            dwCode = sub_00000001407CD480(&tReader, 32);
            if ((unsigned int)nVersion <= 0x5C && dwCode == ' cen')
                dwCode = ' gen';
        }
        pPlace->nClassId = FindItemClass(nTableVersion, dwCode);
    }
    int nSocketed = 0;
    if (!(dwFlags & 0x2200000))
        nSocketed = sub_00000001407CD480(&tReader, 3);
    pPlace->nSocketed = nSocketed;
    return 1;
}
