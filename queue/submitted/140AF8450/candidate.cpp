void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Shared_140AF8450
{
    char a00[0x110];
    unsigned int anVersions[16];            // 0x110
};
struct Table_140AF8F50
{
    unsigned int nVersion;                  // 0x00
    void* pMapping;                         // 0x08
};
// The sixteen index tables of a CASC archive.
struct Tables_140AF8F50
{
    void* p00;                              // 0x00
    const char* szDirectory;                // 0x08
    int nAccess;                              // 0x10
    Table_140AF8F50 tTables[16];            // 0x18
};
int sub_0000000140AF8F50(Tables_140AF8F50* pThis, unsigned int nTable, unsigned int nVersion, bool bOpen);   // 0x0000000140AF8F50
void sub_0000000140AF90E0(Tables_140AF8F50* pThis);   // 0x0000000140AF90E0

// Opens the tables whose versions another process has put into the shared block; 6 when it has not yet.
static __forceinline int BindSubsequent_140AF8450(Tables_140AF8F50* pThis, Shared_140AF8450** ppShared)
{
    Shared_140AF8450* pShared = *ppShared;
    for (unsigned int i = 0; i < 16; ++i)
    {
        if (pShared->anVersions[i] == 0)
            return 6;
    }
    for (unsigned int i = 0; i < 16; ++i)
    {
        if (sub_0000000140AF8F50(pThis, i, pShared->anVersions[i], true) != 0)
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Subsequent Index failed to open existing table file.");
            return 9;
        }
    }
    return 0;
}

// What it means that some tables, or all of them, are not there.
static __forceinline int CheckMissing_140AF8450(int nMode, int nMissing)
{
    if (nMissing != 16)
        return nMode == 4 ? 0 : 9;
    return nMode == 2 || nMode == 3 ? 0x12 : 0;
}

// Finds the tables on disk and creates what is missing.
static __forceinline int OpenAll_140AF8450(Tables_140AF8F50* pThis)
{
    sub_0000000140AF90E0(pThis);
    int nMissing = 16;
    for (unsigned int i = 0; i < 16; ++i)
    {
        if (pThis->tTables[i].nVersion != 0)
        {
            --nMissing;
        }
        else if (pThis->nAccess != 2 && pThis->nAccess != 3)
        {
            const int nResult = sub_0000000140AF8F50(pThis, i, 1, false);
            if (nResult != 0)
            {
                sub_0000000140B57020("casc", 4, "<>", 0, "First-To-Bind Index failed to create backing table file.");
                return nResult;
            }
        }
    }
    if (nMissing != 0)
    {
        const int nResult = CheckMissing_140AF8450(pThis->nAccess, nMissing);
        if (nResult != 0)
            return nResult;
    }
    return 0;
}

static __forceinline void Publish_140AF8450(const Tables_140AF8F50* pThis, Shared_140AF8450* pShared)
{
    for (unsigned int i = 0; i < 16; ++i)
        pShared->anVersions[i] = pThis->tTables[i].nVersion;
}

// Binds the tables: to the versions in the shared block, or, as the first one here, to what is on disk, whose versions it then publishes.
// 0x0000000140AF8450
int sub_0000000140AF8450(Tables_140AF8F50* pThis, const char* szDirectory, int nMode, Shared_140AF8450** ppShared)
{
    Tables_140AF8F50*& pTables = pThis;   // non-original: a reference to the parameter, for the same reason
    // non-original: an empty loop, only for the weight it gives pTables when the compiler hands out registers
    if ((int)(long long)pTables) { for (int nOnce = 1; nOnce < 2; ++nOnce) { } }
    pTables->szDirectory = szDirectory;
    pTables->nAccess = nMode;
    const int nBound = BindSubsequent_140AF8450(pTables, ppShared);
    if (nBound != 6)
        return nBound;
    const int nResult = OpenAll_140AF8450(pTables);
    if (nResult != 0)
        return nResult;
    Publish_140AF8450(pTables, *ppShared);
    return 0;
}
