// Records a type-0x32 command (0x10 bytes) that names a debug marker: formats the name into a 1024-character buffer
// and copies it, terminator included, into the recorder's text arena.
struct Command_140A4C7F0
{
    int nType;                                      // 0x00
    int nSize;                                      // 0x04
    char* szName;                                   // 0x08
};

struct Arena_140A4C7F0
{
    void* Allocate(unsigned int nSize, unsigned int nAlignment);   // 0x0000000140A3AA20
};

extern void* g_0000000141789030[];   // 0x0000000141789030

struct BufferWriter_140BC1810
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

void sub_0000000140BC1A40(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140BC1810* pBuffer);   // 0x0000000140BC1A40

__forceinline int FormatV(char* szBuffer, const char* szFormat, char* pArgs)
{
    if (!szBuffer || !szFormat)
        return -1;
    BufferWriter_140BC1810 tWriter;
    tWriter.pVtbl = g_0000000141789030;
    tWriter.pBegin = szBuffer;
    tWriter.pCursor = szBuffer;
    tWriter.nCapacity = 0x400;
    sub_0000000140BC1A40(szFormat, pArgs, 0, &tWriter);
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

struct Recorder_140A4C7F0
{
    char pad00[0x20];
    Arena_140A4C7F0 tCommands;                      // 0x20
    char pad21[0x27];
    Arena_140A4C7F0 tText;                          // 0x48

    void Record(void* pUnused, const char* szFormat, char* pArgs);
};

// 0x0000000140A4C7F0
void Recorder_140A4C7F0::Record(void* pUnused, const char* szFormat, char* pArgs)
{
    char szName[0x400];
    unsigned int nLength = FormatV(szName, szFormat, pArgs);
    Command_140A4C7F0* pCommand = (Command_140A4C7F0*)tCommands.Allocate(sizeof(Command_140A4C7F0), 8);
    pCommand->nType = 0x32;
    pCommand->nSize = sizeof(Command_140A4C7F0);
    unsigned int nSize = nLength + 1;
    char* szCopy = (char*)tText.Allocate(nSize, 1);
    for (unsigned int i = 0; i < nSize; i++)
        szCopy[i] = szName[i];
    pCommand->szName = szCopy;
}
