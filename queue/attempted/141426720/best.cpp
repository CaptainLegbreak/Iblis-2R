extern void* g_0000000141800ED8[];   // 0x0000000141800ED8
extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140713320();   // 0x0000000140713320

struct Name_141426720
{
    char* pText;                 // +0x00
    unsigned __int64 nLength;    // +0x08
    unsigned __int64 nCapacity;  // +0x10, top bit marks the inline buffer
    char szInline[0x10];         // +0x18

    Name_141426720()
    {
        nLength = 0;
        pText = szInline;
        nCapacity = 0x800000000000000Full;
        pText[0] = 0;
    }
};

struct Base_141426720
{
    void** pVtable;
    Base_141426720() { pVtable = g_0000000141800ED8; }
};

struct Message_141426720 : Base_141426720
{
    Name_141426720 tName;      // +0x08
    void* pCached;       // +0x30
    void* pText0;        // +0x38
    void* pText1;        // +0x40

    Message_141426720();
};

// 0x0000000141426720
Message_141426720::Message_141426720()
{
    sub_0000000140713320();
    void* pEmpty = g_0000000141DEAF58;
    pCached = nullptr;
    pText0 = pEmpty;
    pText1 = pEmpty;
}
