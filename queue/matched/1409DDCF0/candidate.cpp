#include <malloc.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned,unsigned,const char*,int,wchar_t*,int);

struct Sink_1409DDCF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Write(const wchar_t* pText);
};

struct Host_1409DDCF0
{
    char aPad00[0x30];
    Sink_1409DDCF0* pSink;                  // 0x30
};

struct Text_1409DDCF0
{
    char aPad00[8];
    const char* pChars;                     // 0x08
};

struct Writer_1409DDCF0
{
    Host_1409DDCF0* pHost;                  // 0x00
    int* pLength;                           // 0x08
    Text_1409DDCF0* pText;                  // 0x10

    void Flush();
};

// Converts the pending UTF-8 text (with its length) to a terminated wide string on the stack and hands it to the sink.
// 0x00000001409DDCF0
void Writer_1409DDCF0::Flush()
{
    int nLength = *pLength;
    const char* pChars = pText->pChars;
    wchar_t* pWide = (wchar_t*)_alloca((unsigned int)(nLength + 1) * sizeof(wchar_t));
    int nWritten = MultiByteToWideChar(65001, 0, pChars, nLength, pWide, nLength);
    pWide[nWritten] = 0;
    pHost->pSink->Write(pWide);
}
