struct _iobuf;
typedef _iobuf FILE;
extern "C" int __cdecl fclose(FILE* pFile);

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Stream_140B04C70
{
    char pad0[0x20];
    void* pBuffer;     // 0x20
    char pad28[0x20];
    FILE* pFile;       // 0x48
};

// 0x0000000140B04C70
void sub_0000000140B04C70(Stream_140B04C70* pStream)
{
    if (pStream->pFile)
    {
        fclose(pStream->pFile);
        pStream->pFile = nullptr;
    }
    gpfn_00000001418A86E8(pStream->pBuffer);
    pStream->pBuffer = nullptr;
}
