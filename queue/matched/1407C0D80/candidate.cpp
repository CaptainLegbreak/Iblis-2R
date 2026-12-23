// Builds the full path of an entry's file name into the shared buffer, then hands the path to the owner.
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
struct Report_140BEA190;
bool sub_0000000140BEA190(Report_140BEA190* pReport, const char* pPath, bool bCopy);   // 0x0000000140BEA190

struct PathEntry_1407C0D80
{
    char aHeader[12];
    char szFileName[1];
};

struct PathVisitor_1407C0D80
{
    void* pVtbl;
    char* szBuffer;
    const char* szDirectory;
    void** ppOwner;
};

// 0x00000001407C0D80
bool sub_00000001407C0D80(PathVisitor_1407C0D80* pVisitor, PathEntry_1407C0D80* pEntry)
{
    sub_0000000140BC6E70(pVisitor->szBuffer, 780, pVisitor->szDirectory, pEntry->szFileName);
    sub_0000000140BEA190((Report_140BEA190*)(*pVisitor->ppOwner), (const char*)pVisitor->szBuffer, true);
    return true;
}
