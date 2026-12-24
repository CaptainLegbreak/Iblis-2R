// Builds the full path of an entry's file name into the shared buffer, then hands the path to the owner.
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
struct Report_140B6F5A0;
bool sub_0000000140B6F5A0(Report_140B6F5A0* pReport, const char* pPath, bool bCopy);   // 0x0000000140B6F5A0

struct PathEntry_140750550
{
    char aHeader[12];
    char szFileName[1];
};

struct PathVisitor_140750550
{
    void* pVtbl;
    char* szBuffer;
    const char* szDirectory;
    void** ppOwner;
};

// 0x0000000140750550
bool sub_0000000140750550(PathVisitor_140750550* pVisitor, PathEntry_140750550* pEntry)
{
    sub_0000000140B4CA00(pVisitor->szBuffer, 780, pVisitor->szDirectory, pEntry->szFileName);
    sub_0000000140B6F5A0((Report_140B6F5A0*)(*pVisitor->ppOwner), (const char*)pVisitor->szBuffer, true);
    return true;
}
