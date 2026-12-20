struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Object_140657920;
Object_140657920* sub_0000000140657920(Object_140657920* pThis, void* pArg1, void* pArg2);   // 0x0000000140657920

extern void* g_000000014173D308[];   // 0x000000014173D308
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Object_140657A60
{
    void** pVTable;                         // 0x00
    char unk0x08[0xC8];
    void* pD0;                              // 0xD0
    void* pD8;                              // 0xD8
    int nE0;                                // 0xE0
    bool bE4;                               // 0xE4
    void* pE8;                              // 0xE8
    String_140035890 tName;                 // 0xF0
    int n118;                               // 0x118
    bool b11C;                              // 0x11C
    void* p120;                             // 0x120
    void* p128;                             // 0x128
    void* p130;                             // 0x130
    bool b138;                              // 0x138
    String_140035890 tText;                 // 0x140
    bool b168;                              // 0x168
    bool b169;                              // 0x169
    bool b16A;                              // 0x16A
    int n16C;                               // 0x16C
    int n170;                               // 0x170
    float f174;                             // 0x174
    unsigned long long n178;                // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    void* p198;                             // 0x198
    unsigned long long n1A0;                // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
    void* p1C0;                             // 0x1C0
    bool b1C8;                              // 0x1C8
    int n1CC;                               // 0x1CC
    void* p1D0;                             // 0x1D0
    void* p1D8;                             // 0x1D8
    void* p1E0;                             // 0x1E0
    void* p1E8;                             // 0x1E8
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
};

// Constructs the base part, then sets the vtable, the strings and the defaults.
// 0x0000000140657A60
Object_140657A60* sub_0000000140657A60(Object_140657A60* pThis, void* pArg1, void* pArg2)
{
    sub_0000000140657920((Object_140657920*)pThis, pArg1, pArg2);
    pThis->pVTable = g_000000014173D308;
    pThis->pD0 = nullptr;
    pThis->pD8 = nullptr;
    pThis->nE0 = 2;
    pThis->bE4 = false;
    pThis->pE8 = nullptr;
    sub_000000014005CDA0(&pThis->tName, g_00000001415F6C40, 0);
    pThis->b11C = false;
    pThis->p120 = nullptr;
    pThis->p128 = nullptr;
    pThis->p130 = nullptr;
    pThis->b138 = true;
    pThis->tText.pData = pThis->tText.aBuffer;
    pThis->tText.nCapacity = 0x800000000000000F;
    pThis->tText.nSize = 0;
    pThis->tText.pData[0] = '\0';
    pThis->b168 = false;
    pThis->b169 = true;
    pThis->b16A = false;
    pThis->n16C = -1;
    pThis->n170 = -1;
    pThis->f174 = 10.0f;
    pThis->p180 = nullptr;
    pThis->p188 = nullptr;
    pThis->p190 = nullptr;
    pThis->p198 = nullptr;
    pThis->n178 = 1;
    pThis->p1A8 = nullptr;
    pThis->p1B0 = nullptr;
    pThis->p1B8 = nullptr;
    pThis->p1C0 = nullptr;
    pThis->n1A0 = 1;
    pThis->b1C8 = false;
    pThis->n1CC = 0;
    pThis->p1D0 = nullptr;
    pThis->p1D8 = nullptr;
    pThis->p1E0 = nullptr;
    pThis->p1E8 = nullptr;
    pThis->p1F0 = nullptr;
    pThis->p1F8 = nullptr;
    return pThis;
}
