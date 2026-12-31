// iblis: lang:c
#define ANDAND &&
#pragma pack(push, 1)
// One of the four controllers.
typedef struct Pad_1414B11C0
{
    unsigned char bOpen;                    // 0x00
    char pad01;
    unsigned short nVendor;                 // 0x02
    unsigned short nProduct;                // 0x04
    unsigned char bChanged;                 // 0x06
    char pad07;
    unsigned char nAudio;                   // 0x08
    char pad09[0x14 - 0x09];
    int nHandle;                            // 0x14
    int nVersion;                           // 0x18
    char pad1C[0x2408 - 0x1C];
} Pad_1414B11C0;

typedef struct Trigger_1414B11C0
{
    unsigned char nMode;                    // 0x00
    unsigned char aParams[10];              // 0x01
} Trigger_1414B11C0;
typedef struct Report_1414B11C0
{
    unsigned char nId;                      // 0x00
    unsigned char nFlags0;                  // 0x01
    unsigned char nFlags1;                  // 0x02
    unsigned char a03[5];                   // 0x03
    unsigned char nAudio;                   // 0x08
    unsigned char nMute;                    // 0x09
    unsigned char n0A;                      // 0x0A
    Trigger_1414B11C0 tRight;               // 0x0B
    Trigger_1414B11C0 tLeft;                // 0x16
    unsigned char a21[4];                   // 0x21
    unsigned char n25;                      // 0x25
    unsigned char a26[10];                  // 0x26
} Report_1414B11C0;
#pragma pack(pop)

void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern Pad_1414B11C0 g_0000000141C5BC00[4];   // 0x0000000141C5BC00
int sub_00000001414B26D0(int nHandle, const void* pReport, unsigned short nSize);   // 0x00000001414B26D0


static __forceinline void Reset(Pad_1414B11C0* pPad)
{
    if (!pPad) return;
    if (pPad->bOpen != 1)
        return;
    {
    Report_1414B11C0 tReport = { 0, 0 };
    unsigned short nSize = 0;
    if (pPad->nVersion != 0)
    {
        if (0x54C == pPad->nVendor ANDAND 0xCE6 == pPad->nProduct)
        {
            tReport.nId = 2; tReport.nFlags0 = 0x8D; tReport.nFlags1 = 0x5B; tReport.nAudio = pPad->nAudio & 0x30; tReport.nMute = 0;
            pPad->bChanged = 1;
            tReport.tLeft.nMode = 5; memset(tReport.tLeft.aParams, 0, 10); tReport.tRight.nMode = 5; memset(tReport.tRight.aParams, 0, 10);
            tReport.n25 = 0;
            nSize = 0x30;
        }
        else
        {
            tReport.nId = 5;
            tReport.nFlags1 = 3;
            nSize = 0x20;
        }
    }
    sub_00000001414B26D0(pPad->nHandle, &tReport, nSize);
    }
}

// Puts the triggers and lights of every open controller back.
// 0x00000001414B11C0
void sub_00000001414B11C0()
{
    int i;
    for (i = 0; i < 4; ++i)
        Reset(&g_0000000141C5BC00[i]);
}
