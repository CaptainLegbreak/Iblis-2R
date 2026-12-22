struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Node_140238C50;
Node_140238C50* sub_00000001402395A0(void* pTable, const char* pszName);   // 0x00000001402395A0
// iblis: differs this unit's own view of the types; same registers and sizes
unsigned int sub_0000000140BD2480(const char* szPath);   // 0x0000000140BD2480
// iblis: differs returns the hash that its tail call computes; the verified body is declared void
char* sub_0000000140BD1F90(const char* szString);   // 0x0000000140BD1F90
unsigned long long sub_0000000140238060(char* pBuffer, const char* pText, unsigned long long nSize);   // 0x0000000140238060

struct HashTable;
struct Entry_140238B10
{
    unsigned int nHash;                     // 0x00
    char pad04[0x24];
    char* pszName;                          // 0x28
};

struct Log_1402391C0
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

    bool sub_00000001402391C0(const char* szText);   // 0x00000001402391C0
    int sub_0000000140238B10(const char* pszName);
};

struct HashTable
{
    void* sub_000000014023A430(unsigned nHashVal);   // 0x000000014023A430
};

// Adds a name to the log's name table, when the log is on and the name is new, and writes "!name" to the log.
// Returns whether the name is in the table.
// 0x0000000140238B10
int Log_1402391C0::sub_0000000140238B10(const char* pszName)
{
    if (!pszName || !*pszName || !IsEnabled() || !*pszName)
        return 0;
    if (sub_00000001402395A0(aTable, pszName))
        return 1;
    unsigned int nHash = sub_0000000140BD2480(pszName);
    Entry_140238B10* pEntry = (Entry_140238B10*)((HashTable*)aTable)->sub_000000014023A430(nHash);
    pEntry->nHash = nHash;
    if (pEntry->pszName != pszName)
    {
        sub_0000000140BB4BD0()->Free(pEntry->pszName);
        pEntry->pszName = sub_0000000140BD1F90(pszName);
    }
    char szLine[0x100];
    memset(szLine + 1, 0, sizeof(szLine) - 1);
    szLine[0] = '!';
    sub_0000000140238060(szLine, pszName, sizeof(szLine));
    sub_00000001402391C0(szLine);
    return 1;
}
