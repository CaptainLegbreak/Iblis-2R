extern const char g_000000014171AEF0[]; // 0x000000014171AEF0
// Registers c_tween with generated default3 and floating range0..5, then frees temporary text.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void* sub_00000001407CE660(const char* szName, const char* szDefault, int nFlags, const char* szHelp, float fMin, float fMax);   // 0x00000001407CE660

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_0000000140037770
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18
};

void sub_0000000140BC5040(String_0000000140037770* pResult, int nValue);   // 0x0000000140BC5040

// 0x000000014002EB00
void sub_000000014002EB00()
{
    String_0000000140037770 tDefault;
    sub_0000000140BC5040(&tDefault, 3);
    sub_00000001407CE660("c_tween", tDefault.pData, 1, g_000000014171AEF0, 0.0f, 5.0f);
    if ((tDefault.nCapacity & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = tDefault.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}


