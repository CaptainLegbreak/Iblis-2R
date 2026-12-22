void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

union _LARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        long HighPart;
    };
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, _LARGE_INTEGER* lpFileSize);

struct String_140B3E8B0
{
    unsigned char nFlags;               // 0x00, bit 0: the text is in the object
    char pad_0001[7];
    union
    {
        const char* pText;              // 0x08
        char aText[8];
    };

    const char* Text() const { return nFlags & 1 ? aText : pText; }
};

struct Worker_140B3E8B0;
struct Buffer_140B24F90
{
    void* p00;                          // 0x00
    void* pData;                        // 0x08
    unsigned int nSize;                 // 0x10
};
void sub_0000000140B24F90(Buffer_140B24F90* pBuffer, unsigned long long nSize);   // 0x0000000140B24F90
// iblis: differs the file size is passed as all 64 bits here (cmove rdx), so the size parameter is unsigned long long

struct ConfigReader_140B3E500
{
    char pad_0000[0x10];
    Worker_140B3E8B0** ppWorker;        // 0x10
    char pad_0018[0x28];
    unsigned char nState;               // 0x40
    char pad_0041[7];
    String_140B3E8B0 tPath;             // 0x48
    char pad_0058[0x40];
    void* hFile;                        // 0x98
    Buffer_140B24F90 tData;             // 0xA0
    void* pRequest;                     // 0xB8
};

unsigned char sub_0000000140B74FB0(Worker_140B3E8B0* pWorker, void** phFile, const char* szPath, unsigned char nMode);   // 0x0000000140B74FB0
// iblis: differs its definition names its own types for the same values
void* sub_0000000140B751A0(void* pWorker, void* phFile, void* pData, unsigned long long nOffset, int nSize, void (*pfDone)(), void* pContext);   // 0x0000000140B751A0
struct Object_140B3EBF0
{
    void Attach();   // 0x0000000140B3EBF0
};
union Callback_140B3E8B0
{
    void (Object_140B3EBF0::*pfMember)();
    void (*pfPlain)();
};

inline unsigned char ResultFromWorker_140B3E8B0(unsigned char nResult)
{
    switch (nResult)
    {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 5;
    case 3:
        return 2;
    case 4:
        return 7;
    default:
        return 1;
    }
}

// Opens the config file, sizes the buffer to it and starts reading it on the I/O worker; the result is the library's
// error code.
// 0x0000000140B3E500
unsigned char sub_0000000140B3E500(ConfigReader_140B3E500* pThis, _LARGE_INTEGER tSize)
{
    const unsigned char nOpened = sub_0000000140B74FB0(*pThis->ppWorker, &pThis->hFile, pThis->tPath.Text(), 2);
    if (nOpened != 0)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to open the config file for reading.");
        return ResultFromWorker_140B3E8B0(nOpened);
    }
    pThis->nState = 1;
    sub_0000000140B24F90(&pThis->tData, !GetFileSizeEx(pThis->hFile, &tSize) ? 0 : tSize.QuadPart);
    pThis->pRequest = sub_0000000140B751A0(*pThis->ppWorker, &pThis->hFile, pThis->tData.pData, 0, (int)pThis->tData.nSize, Callback_140B3E8B0{ &Object_140B3EBF0::Attach }.pfPlain, pThis);
    return pThis->pRequest == nullptr;
}
