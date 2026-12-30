// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct CRITICAL_SECTION_14006DFD0;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14006DFD0*);   // 0x000000014154E860
// iblis: differs the import by its Windows name, called with the section
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14006DFD0*);   // 0x000000014154E858
// iblis: differs the import by its Windows name, called with the section
extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline char* end() { return pData + nSize; }
    __forceinline void push_back(char c)
    {
        const unsigned long long nNew = nSize + 1;
        reserve(nNew);
        *end() = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};

// Goes into a folder: the name follows the path, or takes its place when it starts at the root or names a drive.
inline void AppendFolder_141476AC0(String_1400357E0& tPath, const String_1400357E0& tName)
{
    if (tName.nSize == 0)
        return;
    if (tName.pData[0] == '\\' || (tName.nSize > 1 && tName.pData[1] == ':'))
    {
        tPath.assign(tName.pData, tName.nSize);
        if (*(tPath.end() - 1) == '\\')
            return;
        tPath.push_back('\\');
    }
    else
    {
        tPath.append(tName.pData, tName.nSize);
        tPath.push_back('\\');
    }
}
String_1400357E0 sub_0000000141476AC0(int nFolder);   // 0x0000000141476AC0
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct Lock_1414504C0
{
    CRITICAL_SECTION_14006DFD0* p;
    __forceinline explicit Lock_1414504C0(CRITICAL_SECTION_14006DFD0* pSection)
    {
        EnterCriticalSection(pSection);
        p = pSection;
    }
    __forceinline ~Lock_1414504C0() { LeaveCriticalSection(p); }
};
struct Table_141450ED0
{
    char pad0[8];                               // 0x00
    char aSection[0x28];                        // 0x08
};
String_1400357E0 sub_0000000141477E50(const String_1400357E0& tFolder, void* pFirst);   // 0x0000000141477E50
unsigned long sub_0000000140B4BFA0(const char* szPath);   // 0x0000000140B4BFA0
void sub_0000000141450ED0(Table_141450ED0* pTable, void* pFirst, void* pSecond, bool bFlag);   // 0x0000000141450ED0

__forceinline unsigned long Remove2_1414502E0(const String_1400357E0& tPath, void* pFirst)
{
    const String_1400357E0& tFile = sub_0000000141477E50(tPath, pFirst);
    return sub_0000000140B4BFA0(tFile.pData);
}
__forceinline bool RemoveFile_1414502E0(void* pFirst)
{
    String_1400357E0 tName(g_0000000141568C30, 0);
    String_1400357E0 tPath(sub_0000000141476AC0(0));
    AppendFolder_141476AC0(tPath, tName);
    unsigned long nError;
    {
        const String_1400357E0& tFile = sub_0000000141477E50(tPath, pFirst);
        nError = sub_0000000140B4BFA0(tFile.pData);
    }
    return nError == 0;
}

// 0x00000001414502E0
// Removes an entry's file from the folder, with the table locked, and tells the callbacks when that worked.
bool sub_00000001414502E0(Table_141450ED0* pTable, void* pFirst)
{
    Lock_1414504C0 tLock(reinterpret_cast<CRITICAL_SECTION_14006DFD0*>(pTable->aSection));
    if (RemoveFile_1414502E0(pFirst))
    {
        String_1400357E0 tEmpty;
        sub_0000000141450ED0(pTable, pFirst, &tEmpty, true);
        return true;
    }
    return false;
}
