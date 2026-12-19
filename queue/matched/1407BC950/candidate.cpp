typedef char* va_list_1407BC950;
extern "C" void __cdecl __va_start(va_list_1407BC950*, ...);
#pragma intrinsic(__va_start)
struct _iobuf;
extern "C" int __cdecl fflush(_iobuf* pStream);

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
        nCapacity = 0x800000000000000f;
        aBuffer[0] = 0;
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

struct Log_140BEA420 { void* p0; void* pStream; };
void sub_0000000140BC1690(String_140035890* pString, const char* pFormat, void* pArgs);   // 0x0000000140BC1690
void sub_0000000140BEA420(Log_140BEA420* pLog, const char* szFormat, ...);   // 0x0000000140BEA420
extern const char g_0000000141718A84[];   // 0x0000000141718A84

struct Writer_1407BC950 { Log_140BEA420* pLog; };

// 0x00000001407BC950
void sub_00000001407BC950(Writer_1407BC950* self, const char* szFormat, ...)
{
    va_list_1407BC950 args;
    __va_start(&args, szFormat);
    String_140035890 tText;
    sub_0000000140BC1690(&tText, szFormat, args);
    sub_0000000140BEA420(self->pLog, "%s", tText.pData);
    sub_0000000140BEA420(self->pLog, g_0000000141718A84);
    if (self->pLog->pStream)
        fflush(static_cast<_iobuf*>(self->pLog->pStream));
}
