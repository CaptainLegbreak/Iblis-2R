// Turns a code address into "module path, section number, offset in section" for crash reports: finds the
// module from the address's allocation base (the main module if none), its path, and the PE section holding it.
#include <string.h>

struct MEMORY_BASIC_INFORMATION_140BD4DF0
{
    void* BaseAddress;
    void* AllocationBase;
    unsigned long AllocationProtect;
    unsigned short PartitionId;
    unsigned long long RegionSize;
    unsigned long State;
    unsigned long Protect;
    unsigned long Type;
};

struct IMAGE_SECTION_HEADER_140BD4DF0
{
    unsigned char Name[8];
    unsigned long VirtualSize;
    unsigned long VirtualAddress;
    unsigned long SizeOfRawData;
    unsigned long PointerToRawData;
    unsigned long PointerToRelocations;
    unsigned long PointerToLinenumbers;
    unsigned short NumberOfRelocations;
    unsigned short NumberOfLinenumbers;
    unsigned long Characteristics;
};

struct IMAGE_NT_HEADERS_140BD4DF0
{
    unsigned long Signature;                // 0x00
    unsigned short Machine;                 // 0x04
    unsigned short NumberOfSections;        // 0x06
    unsigned long TimeDateStamp;
    unsigned long PointerToSymbolTable;
    unsigned long NumberOfSymbols;
    unsigned short SizeOfOptionalHeader;    // 0x14
    unsigned short Characteristics;
};

struct IMAGE_DOS_HEADER_140BD4DF0
{
    unsigned short e_magic;
    unsigned short aUnused[29];
    long e_lfanew;                          // 0x3C
};

extern "C" __declspec(dllimport) unsigned long long __stdcall VirtualQuery(const void* pAddress, MEMORY_BASIC_INFORMATION_140BD4DF0* pBuffer, unsigned long long nLength);
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleW(const wchar_t* pModuleName);
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* hModule, wchar_t* pFilename, unsigned long nSize);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long nFlags, const wchar_t* pWide, int nWide, char* pMulti, int nMulti, const char* pDefault, int* pUsedDefault);

// 0x0000000140BD4DF0
void sub_0000000140BD4DF0(void* pAddress, char* pModule, unsigned int nModuleSize, unsigned int* pSection, unsigned int* pOffset)
{
    memcpy(pModule, "<unknown>", 9);
    pModule[9] = 0;
    *pOffset = 0;
    *pSection = 0;

    MEMORY_BASIC_INFORMATION_140BD4DF0 tInfo;
    if (!VirtualQuery(pAddress, &tInfo, sizeof(tInfo)))
        return;

    unsigned long long hModule = (unsigned long long)tInfo.AllocationBase;
    if (!hModule)
        hModule = (unsigned long long)GetModuleHandleW(0);

    wchar_t aPath[260];
    if (!GetModuleFileNameW((void*)hModule, aPath, 260))
        return;
    IMAGE_DOS_HEADER_140BD4DF0* pDos = (IMAGE_DOS_HEADER_140BD4DF0*)hModule;
    if (!pDos || pDos->e_magic != 0x5A4D || !pDos->e_lfanew)
        return;
    IMAGE_NT_HEADERS_140BD4DF0* pNt = (IMAGE_NT_HEADERS_140BD4DF0*)(hModule + pDos->e_lfanew);
    if (pNt->Signature != 0x4550)
        return;

    IMAGE_SECTION_HEADER_140BD4DF0* pHeader = (IMAGE_SECTION_HEADER_140BD4DF0*)((unsigned long long)pNt + 0x18 + pNt->SizeOfOptionalHeader);
    unsigned int nRva = (unsigned int)((unsigned long long)pAddress - hModule);
    for (unsigned int i = 0; i < pNt->NumberOfSections; ++i, ++pHeader)
    {
        unsigned int nStart = pHeader->VirtualAddress;
        unsigned int nSize = pHeader->SizeOfRawData > pHeader->VirtualSize ? pHeader->SizeOfRawData : pHeader->VirtualSize;
        if (nRva >= nStart && nRva <= nStart + nSize)
        {
            *pSection = i + 1;
            *pOffset = nRva - nStart;
            WideCharToMultiByte(65001, 0, aPath, -1, pModule, 260, 0, 0);
            return;
        }
    }
}
