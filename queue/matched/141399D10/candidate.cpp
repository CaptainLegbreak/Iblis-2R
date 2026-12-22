#include <windows.h>
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slot0;
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_141399D10
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    char aBuffer[16];

    ~String_141399D10()
    {
        if (!bNotOwned) {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct WideString_141399D10
{
    wchar_t* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];

    ~WideString_141399D10()
    {
        if (!bNotOwned) {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Path_141399D10;
String_141399D10 sub_0000000141399A50(const Path_141399D10* pPath); // 0x141399A50
WideString_141399D10 sub_000000014132C130(const String_141399D10& tString); // 0x14132C130

// 0x141399D10
bool sub_0000000141399D10(const Path_141399D10* pPath)
{
    WideString_141399D10 tWide = sub_000000014132C130(sub_0000000141399A50(pPath));
    // non-original: a lambda around the rest; its copies give the values the original's registers
    return [&]() mutable -> bool
    {
            DWORD nAttributes = GetFileAttributesW(tWide.pData);
            bool bDirectory;
            if (nAttributes == INVALID_FILE_ATTRIBUTES)
                bDirectory = false;
            else
                bDirectory = (nAttributes >> 4) & 1;
            return bDirectory;
    }();
}
