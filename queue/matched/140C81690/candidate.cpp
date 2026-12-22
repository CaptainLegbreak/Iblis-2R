struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[16];                                // 0x18

    String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000000Full;
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

void sub_0000000140C50C20(void* p, const char* szFormat, ...);   // 0x0000000140C50C20
const char* sub_0000000140C81620(unsigned int nCode);   // 0x0000000140C81620
void sub_0000000140BD1C10(const char*, int, const char*, int, const char*, ...);   // 0x0000000140BD1C10

struct Request_0000000140C569F0;
struct Name_0000000140C569F0
{
    const char* szName;                              // 0x00
};

// Logs a failed request on the error-report channel: the request's message formatted with its name, the code's
// text and the code. Nothing is logged for code 0.
// 0x0000000140C81690
void sub_0000000140C81690(Request_0000000140C569F0* pRequest, const char* pFormat, int nStatus, Name_0000000140C569F0* pName)
{
    if (!nStatus)
        return;
    String_140035890 tMessage;
    sub_0000000140C50C20(&tMessage, pFormat, pName->szName);
    sub_0000000140BD1C10("BGSErrorReportHelper", 4, "<>", 0, "%s %s[Code: %d]", tMessage.pData, sub_0000000140C81620(nStatus), nStatus);
}
