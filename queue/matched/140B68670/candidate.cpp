void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
extern const char* g_0000000141D1C710[];   // 0x0000000141D1C710

struct Table_140B68670
{
    char aData[0x78];
};

struct Header_140B68670
{
    char pad000[0x110];
    unsigned int aTableSizes[1];        // 0x110
};

struct Storage_140B68670;
unsigned int sub_0000000140B72620(Storage_140B68670* pStorage, unsigned int nTable, Table_140B68670* pTable, unsigned int* pSize);   // 0x0000000140B72620

struct Casc_140B68670
{
    char pad000[0x60];
    Header_140B68670* pHeader;          // 0x60
    char pad068[0xB0 - 0x68];
    char tStorage[0x1C8 - 0xB0];        // 0xB0
    Table_140B68670 aTables[1];         // 0x1C8
};

// Writes table nTable out and records its new size in the header; logs and returns the error code on failure.
// 0x0000000140B68670
unsigned int sub_0000000140B68670(Casc_140B68670* pThis, unsigned int nTable, void* pUnused, unsigned int nSize)
{
    nSize = 0;
    unsigned int nError = sub_0000000140B72620(reinterpret_cast<Storage_140B68670*>(pThis->tStorage), nTable, &pThis->aTables[nTable], &nSize);
    if (nError)
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to flush table '%u'. Error (%u): %s", nTable, nError, g_0000000141D1C710[nError]);
        return nError;
    }
    pThis->pHeader->aTableSizes[nTable] = nSize;
    return 0;
}
