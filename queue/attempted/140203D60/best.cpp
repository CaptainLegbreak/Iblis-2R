// Parses the loaded .txt into the records the callback hands back, and, when the bin switch is on, writes them out as
// the table's .bin (the record count, then the records).
#include "D2Assert.h"
using Size = unsigned long long;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
struct Callback_140203F60
{
    virtual void Destroy(unsigned int nFlags);
    virtual void* Invoke(unsigned long long&& nRecords);
};
// A tagged small-buffer slot: the held callback is inline, or on the heap when bit 0 is set.
struct Function_140203F60
{
    Tagged14005F1C0 tTagged;      // 0x00

    Callback_140203F60* Get()
    {
        return tTagged.bHeap ? (Callback_140203F60*)(tTagged.nValue & ~1ull) : (Callback_140203F60*)&tTagged;
    }
    void* operator()(unsigned long long nRecords)
    {
        return Get()->Invoke(static_cast<unsigned long long&&>(nRecords));
    }
};

struct TxtReader_140760C70
{
    char unk0x00[0x20];
    int nRecords;                           // 0x20
};
struct D2BinFieldStrc;
void sub_00000001407612B0(TxtReader_140760C70* pReader, D2BinFieldStrc* pFields, void* pRecords, int nRecords, int nRecordSize, unsigned char nVersion);   // 0x00000001407612B0
void sub_0000000140760F70(TxtReader_140760C70* pReader);   // 0x0000000140760F70
// iblis: differs the reader, freed here, is the parsed text this unit names TxtReader

extern unsigned char g_0000000141C781E7;                        // 0x0000000141C781E7
void sub_0000000140B4CC80(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140B4CC80
void sub_00000001401FBF40(void**, unsigned char, const char*);  // 0x00000001401FBF40
extern "C" __declspec(dllimport) int WriteFile(void*, const void*, unsigned, unsigned*, void*);
extern "C" __declspec(dllimport) unsigned GetLastError();
extern "C" __declspec(dllimport) int CloseHandle(void*);

// The end of a path without its extension: the last dot after the last slash that isn't the name's first character.
static __forceinline const char* FindExtension(const char* szPath)
{
    const char* pDot = nullptr;
    bool bStart = true;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*szPath == '.' && !bStart)
            pDot = szPath;
        else
            bStart = false;
    }
    return pDot ? pDot : szPath;
}

// 0x0000000140203D60
void sub_0000000140203D60(unsigned char nVersion, TxtReader_140760C70** ppReader, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, Function_140203F60& tCallback, unsigned char nVersion2)
{
    D2_ASSERT(*ppReader);
    const int nRecords = (*ppReader)->nRecords;
    const Size nBytes = (unsigned int)nRecords * nRecordSize;
    void* pRecords = tCallback((unsigned int)nRecords);
    sub_00000001407612B0(*ppReader, pFields, pRecords, nRecords, (int)nRecordSize, nVersion2);
    sub_0000000140760F70(*ppReader);
    if (g_0000000141C781E7 && *szTable)
    {
        char szPath[0x30C];
        sub_0000000140B4CC80(szPath, sizeof(szPath), szTable, FindExtension(szTable) - szTable, ".bin");
        int nCount = nRecords;
        void* storage;
        sub_00000001401FBF40(&storage, nVersion, szPath);
        struct { void* v; } handleHeld;   // non-original: a one-member struct decides the register
        handleHeld.v = storage;
        if (handleHeld.v != (void*)-1)
        {
            if (!WriteFile(handleHeld.v, &nCount, 4, (unsigned*)&storage, nullptr))
                GetLastError();
            if (!WriteFile(handleHeld.v, pRecords, (unsigned)nBytes, (unsigned*)&storage, nullptr))
                GetLastError();
            CloseHandle(handleHeld.v);
        }
    }
}
