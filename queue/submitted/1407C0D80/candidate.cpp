// Builds the full path of an entry's file name into the shared buffer, then hands the path to the owner.
void sub_0000000140BC6E70(char* szBuffer, int nBufferSize, const char* szDirectory, const char* szFileName);   // 0x0000000140BC6E70
void sub_0000000140BEA190(void* pOwner, const char* szPath, bool bFlag);   // 0x0000000140BEA190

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
    sub_0000000140BEA190(*pVisitor->ppOwner, pVisitor->szBuffer, true);
    return true;
}
