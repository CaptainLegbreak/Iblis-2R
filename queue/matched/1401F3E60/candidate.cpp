struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Node_1401F3FA0;
Node_1401F3FA0* sub_00000001401F48F0(void* pTable, const char* pszName);   // 0x00000001401F48F0
// iblis: differs this unit's own view of the types; same registers and sizes
unsigned int sub_0000000140B577D0(const char* szPath);   // 0x0000000140B577D0
// iblis: differs returns the hash that its tail call computes; the verified body is declared void
char* sub_0000000140B572E0(const char* szString);   // 0x0000000140B572E0
unsigned long long sub_00000001401F33B0(char* pBuffer, const char* pText, unsigned long long nSize);   // 0x00000001401F33B0

struct HashTable;
struct Entry_1401F3E60
{
    unsigned int nHash;                     // 0x00
    char pad04[0x24];
    char* pszName;                          // 0x28
};

struct Log_1401F4510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int IsEnabled();

    char pad08[0x48];
    char aTable[0x90];                      // 0x50
    void* pFile;                            // 0xE0

    bool sub_00000001401F4510(const char* szText);   // 0x00000001401F4510
    int sub_00000001401F3E60(const char* pszName);
};

struct HashTable
{
    void* sub_00000001401F5780(unsigned nHashVal);   // 0x00000001401F5780
};

// Adds a name to the log's name table, when the log is on and the name is new, and writes "!name" to the log.
// Returns whether the name is in the table.
// 0x00000001401F3E60
int Log_1401F4510::sub_00000001401F3E60(const char* pszName)
{
    if (!pszName || !*pszName || !IsEnabled() || !*pszName)
        return 0;
    if (sub_00000001401F48F0(aTable, pszName))
        return 1;
    unsigned int nHash = sub_0000000140B577D0(pszName);
    Entry_1401F3E60* pEntry = (Entry_1401F3E60*)((HashTable*)aTable)->sub_00000001401F5780(nHash);
    pEntry->nHash = nHash;
    if (pEntry->pszName != pszName)
    {
        sub_0000000140B3AC60()->Free(pEntry->pszName);
        pEntry->pszName = sub_0000000140B572E0(pszName);
    }
    char szLine[0x100];
    memset(szLine + 1, 0, sizeof(szLine) - 1);
    szLine[0] = '!';
    sub_00000001401F33B0(szLine, pszName, sizeof(szLine));
    sub_00000001401F4510(szLine);
    return 1;
}
