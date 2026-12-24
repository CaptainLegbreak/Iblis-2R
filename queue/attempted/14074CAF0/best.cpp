typedef char* va_list_14074CAF0;
extern "C" void __cdecl __va_start(va_list_14074CAF0*, ...);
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[16];                                // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000f;
        aBuffer[0] = 0;
    }

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Log_140B6F830 { void* p0; void* pStream; };
void sub_0000000140B47350(String_1400357E0* pString, const char* pFormat, void* pArgs);   // 0x0000000140B47350
void sub_0000000140B6F830(Log_140B6F830* pLog, const char* szFormat, ...);   // 0x0000000140B6F830

struct Writer_14074CAF0 { Log_140B6F830* pLog; };

// 0x000000014074CAF0
void sub_000000014074CAF0(Writer_14074CAF0* self, const char* szFormat, ...)
{
    va_list_14074CAF0 args;
    __va_start(&args, szFormat);
    String_1400357E0 tText;
    sub_0000000140B47350(&tText, szFormat, args);
    sub_0000000140B6F830(self->pLog, "%s", tText.pData);
    sub_0000000140B6F830(self->pLog, "\n");
    if (self->pLog->pStream)
        fflush(static_cast<_iobuf*>(self->pLog->pStream));
}
