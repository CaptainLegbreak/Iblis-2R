extern void* g_0000000141E15D18; // 0x0000000141E15D18
// Registers the r_reload_shaders setting with a default text built at startup, then frees that text.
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

// 0x0000000140035380
void sub_0000000140035380()
{
    String_0000000140037770 tDefault;
    sub_0000000140BC5040(&tDefault, 0);
    void* pSetting = sub_00000001407CE660("sc_index", tDefault.pData, 0, "SpriteCache: Spritesheet index", 0.0f, 0.0f);
    if ((tDefault.nCapacity & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = tDefault.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    g_0000000141E15D18 = pSetting;
}


