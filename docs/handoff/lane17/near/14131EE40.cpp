struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern void* g_00000001417F77E0[];   // 0x00000001417F77E0

struct Key_14131EE40 { const char* data; unsigned long long size; };
struct Text_14131EE40 : String_140035890
{
    Text_14131EE40() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    Text_14131EE40(const Key_14131EE40& tText) { sub_000000014005CDA0(this, tText.data, tText.size); }
    Text_14131EE40(const Text_14131EE40& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
};
struct Vtbl_14131EE40
{
    const void* p;
    Vtbl_14131EE40(const void* pTable) : p(pTable) {}
};
struct Map_14131EE40
{
    unsigned long long nBuckets;    // 0x00
    void* pBuckets;                 // 0x08
    unsigned long long nCount;      // 0x10
    float fMaxLoad;                 // 0x18
    Map_14131EE40() { nBuckets = 8; nCount = 0; pBuckets = nullptr; fMaxLoad = 1.0f; }
};
// An empty function object: bit 0 set and no pointer.
struct Function_14131EE40
{
    unsigned long long nValue;
    void* aStorage[4];
    Function_14131EE40() { aStorage[0] = nullptr; aStorage[1] = nullptr; aStorage[2] = nullptr; aStorage[3] = nullptr; nValue = 1; }
};
struct Stats_14131EE40
{
    double dAverage;                // 0x00
    double dMin;                    // 0x08
    double dMax;                    // 0x10
    double dTotal;                  // 0x18
};

// What every console variable holds: its names, its flags, the running stats and the two callbacks.
struct VarBase_14131EE40
{
    Vtbl_14131EE40 tVtbl;           // 0x00
    Text_14131EE40 tName;           // 0x08
    Text_14131EE40 tHelp;           // 0x30
    Text_14131EE40 tType;           // 0x58
    Text_14131EE40 tKind;           // 0x80
    int nFlags;                     // 0xA8
    int nUnknownAC;                 // 0xAC
    int nUnknownB0;                 // 0xB0
    Stats_14131EE40 tStats;         // 0xB8
    Map_14131EE40 tMap;             // 0xD8
    Text_14131EE40 tText;           // 0xF8
    int nMode;                      // 0x120
    Function_14131EE40 tPrint;      // 0x128
    Function_14131EE40 tParse;      // 0x150

    VarBase_14131EE40(const Key_14131EE40& tName, const Key_14131EE40& tHelp, const Text_14131EE40& tType, const Text_14131EE40& tKind, int nFlags);
};

// 0x000000014131EE40
VarBase_14131EE40::VarBase_14131EE40(const Key_14131EE40& tNewName, const Key_14131EE40& tNewHelp, const Text_14131EE40& tNewType, const Text_14131EE40& tNewKind, int nNewFlags)
    : tVtbl(g_00000001417F77E0), tName(tNewName), tHelp(tNewHelp), tType(tNewType), tKind(tNewKind), nFlags(nNewFlags),
      nUnknownAC(0), nUnknownB0(0), nMode(1)
{
    tStats.dAverage = 0;
    tStats.dMin = 0;
    tStats.dMax = 0;
    tStats.dTotal = 0;
}
