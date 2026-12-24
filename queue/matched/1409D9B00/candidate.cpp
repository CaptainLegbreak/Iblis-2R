// Records a type-0x32 command (0x10 bytes) that names a debug marker: formats the name into a 1024-character buffer
// and copies it, terminator included, into the recorder's text arena.
struct Command_1409D9B00
{
    int nType;                                      // 0x00
    int nSize;                                      // 0x04
    char* szName;                                   // 0x08
};

struct Arena_1409D9B00
{
    void* Allocate(unsigned int nSize, unsigned int nAlignment);   // 0x00000001409C7D30
};

extern void* g_000000014169BD98[];   // 0x000000014169BD98

struct BufferWriter_140B474D0
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

void sub_0000000140B47700(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140B474D0* pBuffer);   // 0x0000000140B47700

__forceinline int FormatV(char* szBuffer, const char* szFormat, char* pArgs)
{
    if (!szBuffer || !szFormat)
        return -1;
    BufferWriter_140B474D0 tWriter;
    tWriter.pVtbl = g_000000014169BD98;
    tWriter.pBegin = szBuffer;
    tWriter.pCursor = szBuffer;
    tWriter.nCapacity = 0x400;
    sub_0000000140B47700(szFormat, pArgs, 0, &tWriter);
    char* pEnd = tWriter.pCursor;
    unsigned long long nLength = pEnd - tWriter.pBegin;
    if (nLength >= tWriter.nCapacity)
    {
        pEnd = tWriter.pBegin + tWriter.nCapacity - 1;
        nLength = tWriter.nCapacity - 1;
    }
    *pEnd = 0;
    return (int)nLength;
}

struct Recorder_1409D9B00
{
    char pad00[0x20];
    Arena_1409D9B00 tCommands;                      // 0x20
    char pad21[0x27];
    Arena_1409D9B00 tText;                          // 0x48

    void Record(void* pUnused, const char* szFormat, char* pArgs);
};

// 0x00000001409D9B00
void Recorder_1409D9B00::Record(void* pUnused, const char* szFormat, char* pArgs)
{
    char szName[0x400];
    unsigned int nLength = FormatV(szName, szFormat, pArgs);
    Command_1409D9B00* pCommand = (Command_1409D9B00*)tCommands.Allocate(sizeof(Command_1409D9B00), 8);
    pCommand->nType = 0x32;
    pCommand->nSize = sizeof(Command_1409D9B00);
    unsigned int nSize = nLength + 1;
    char* szCopy = (char*)tText.Allocate(nSize, 1);
    for (unsigned int i = 0; i < nSize; i++)
        szCopy[i] = szName[i];
    pCommand->szName = szCopy;
}
