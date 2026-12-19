struct _iobuf;
typedef _iobuf FILE;
extern "C" int __cdecl fclose(FILE* pFile);

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Stream_140B7EBE0
{
    char pad0[0x20];
    void* pBuffer;     // 0x20
    char pad28[0x20];
    FILE* pFile;       // 0x48
};

// 0x0000000140B7EBE0
void sub_0000000140B7EBE0(Stream_140B7EBE0* pStream)
{
    if (pStream->pFile)
    {
        fclose(pStream->pFile);
        pStream->pFile = nullptr;
    }
    gpfn_0000000141997548(pStream->pBuffer);
    pStream->pBuffer = nullptr;
}
