#include <malloc.h>
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned,unsigned,const char*,int,wchar_t*,int);

struct Sink_140A50A90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Write(const wchar_t* pText);
};

struct Host_140A50A90
{
    char aPad00[0x30];
    Sink_140A50A90* pSink;                  // 0x30
};

struct Text_140A50A90
{
    char aPad00[8];
    const char* pChars;                     // 0x08
};

struct Writer_140A50A90
{
    Host_140A50A90* pHost;                  // 0x00
    Text_140A50A90* pText;                  // 0x08

    void Flush();
};

// Converts the pending terminated UTF-8 text to a wide string on the stack and hands it to the sink.
// 0x0000000140A50A90
void Writer_140A50A90::Flush()
{
    const char* pChars = pText->pChars;
    wchar_t* pWide = (wchar_t*)_alloca((strlen(pChars) + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, pChars, -1, pWide, 0x3fffffff);
    pHost->pSink->Write(pWide);
}
