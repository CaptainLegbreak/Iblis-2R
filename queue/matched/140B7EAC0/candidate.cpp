struct _iobuf;
typedef struct _iobuf FILE;

extern "C" unsigned long long __cdecl _fread_nolock(void* pBuffer, unsigned long long nElementSize, unsigned long long nCount, FILE* pStream);
FILE* sub_0000000141582480(const char* szPath, const char* szMode);   // 0x0000000141582480

struct Stream_140B7EAC0
{
    char pad00[0x20];
    const char* szPath;                     // 0x20
    char pad28[0x48 - 0x28];
    FILE* pFile;                            // 0x48
};

// Reads from the stream's file, opening it on first use: -2 for an empty read, -1 when the file will not open.
// 0x0000000140B7EAC0
long long sub_0000000140B7EAC0(void* pBuffer, unsigned long long nElementSize, unsigned long long nCount, Stream_140B7EAC0* pStream)
{
    if (nCount == 0)
        return -2;

    FILE* pFile = pStream->pFile;
    if (!pFile)
    {
        pFile = sub_0000000141582480(pStream->szPath, "rb");
        pStream->pFile = pFile;
        if (!pFile)
            return -1;
    }
    return _fread_nolock(pBuffer, nElementSize, nCount, pFile);
}
