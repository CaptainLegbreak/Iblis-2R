// Registers the compile_shader_bundle setting with a default text built at startup, then frees that text.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void* sub_000000014075D720(const char* szName, const char* szDefault, int nFlags, const char* szHelp, float fMin, float fMax);   // 0x000000014075D720

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_0000000140037750
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18
};

void sub_0000000140B4AD00(String_0000000140037750* pResult, int nValue);   // 0x0000000140B4AD00

// 0x0000000140037750
void sub_0000000140037750()
{
    String_0000000140037750 tDefault;
    sub_0000000140B4AD00(&tDefault, 0);
    sub_000000014075D720("compile_shader_bundle", tDefault.pData, 0, "Programmer only!", 0.0f, 0.0f);
    if ((tDefault.nCapacity & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = tDefault.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
