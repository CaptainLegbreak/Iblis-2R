struct Setting_140580780;
extern Setting_140580780* g_0000000141D278F0;   // 0x0000000141D278F0
// Registers a console setting and frees its temporary default text.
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
struct String_00000001400376C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18
};

void sub_0000000140B4AD00(String_00000001400376C0* pResult, int nValue);   // 0x0000000140B4AD00

// 0x00000001400371B0
void sub_00000001400371B0()
{
    String_00000001400376C0 tDefault;
    sub_0000000140B4AD00(&tDefault, 1);
    void* pSetting = sub_000000014075D720("r_draw_walls", tDefault.pData, 0, "Draw/hide walls", 0.0f, 0.0f);
    if ((tDefault.nCapacity & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = tDefault.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    g_0000000141D278F0 = (Setting_140580780*)pSetting;
}


