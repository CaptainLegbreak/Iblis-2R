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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14130AEB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    char aBuffer[16];

    ~String_14130AEB0()
    {
        if (!bNotOwned) {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct WideString_14130AEB0
{
    wchar_t* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];

    ~WideString_14130AEB0()
    {
        if (!bNotOwned) {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Path_14130AEB0;
String_14130AEB0 sub_000000014130ABF0(const Path_14130AEB0* pPath); // 0x14130ABF0
WideString_14130AEB0 sub_00000001412A5B80(const String_14130AEB0& tString); // 0x1412A5B80

// 0x14130AEB0
bool sub_000000014130AEB0(const Path_14130AEB0* pPath)
{
    WideString_14130AEB0 tWide = sub_00000001412A5B80(sub_000000014130ABF0(pPath));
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
