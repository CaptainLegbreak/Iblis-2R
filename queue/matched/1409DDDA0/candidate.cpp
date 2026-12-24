#include <malloc.h>
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned,unsigned,const char*,int,wchar_t*,int);

struct Sink_1409DDDA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Write(const wchar_t* pText);
};

struct Host_1409DDDA0
{
    char aPad00[0x30];
    Sink_1409DDDA0* pSink;                  // 0x30
};

struct Text_1409DDDA0
{
    char aPad00[8];
    const char* pChars;                     // 0x08
};

struct Writer_1409DDDA0
{
    Host_1409DDDA0* pHost;                  // 0x00
    Text_1409DDDA0* pText;                  // 0x08

    void Flush();
};

// Converts the pending terminated UTF-8 text to a wide string on the stack and hands it to the sink.
// 0x00000001409DDDA0
void Writer_1409DDDA0::Flush()
{
    const char* pChars = pText->pChars;
    wchar_t* pWide = (wchar_t*)_alloca((strlen(pChars) + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, pChars, -1, pWide, 0x3fffffff);
    pHost->pSink->Write(pWide);
}
