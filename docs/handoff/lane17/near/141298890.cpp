struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern void* g_000000014170A5C8[];   // 0x000000014170A5C8

struct Key_141298890 { const char* data; unsigned long long size; };
struct Text_141298890 : String_1400357E0
{
    Text_141298890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    Text_141298890(const Key_141298890& tText) { sub_000000014005CDB0(this, tText.data, tText.size); }
    Text_141298890(const Text_141298890& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }
};
struct Vtbl_141298890
{
    const void* p;
    Vtbl_141298890(const void* pTable) : p(pTable) {}
};
struct Map_141298890
{
    unsigned long long nBuckets;    // 0x00
    void* pBuckets;                 // 0x08
    unsigned long long nCount;      // 0x10
    float fMaxLoad;                 // 0x18
    Map_141298890() { nBuckets = 8; nCount = 0; pBuckets = nullptr; fMaxLoad = 1.0f; }
};
// An empty function object: bit 0 set and no pointer.
struct Function_141298890
{
    unsigned long long nValue;
    void* aStorage[4];
    Function_141298890() { aStorage[0] = nullptr; aStorage[1] = nullptr; aStorage[2] = nullptr; aStorage[3] = nullptr; nValue = 1; }
};
struct Stats_141298890
{
    double dAverage;                // 0x00
    double dMin;                    // 0x08
    double dMax;                    // 0x10
    double dTotal;                  // 0x18
};

// What every console variable holds: its names, its flags, the running stats and the two callbacks.
struct VarBase_141298890
{
    Vtbl_141298890 tVtbl;           // 0x00
    Text_141298890 tName;           // 0x08
    Text_141298890 tHelp;           // 0x30
    Text_141298890 tType;           // 0x58
    Text_141298890 tKind;           // 0x80
    int nFlags;                     // 0xA8
    int nUnknownAC;                 // 0xAC
    int nUnknownB0;                 // 0xB0
    Stats_141298890 tStats;         // 0xB8
    Map_141298890 tMap;             // 0xD8
    Text_141298890 tText;           // 0xF8
    int nMode;                      // 0x120
    Function_141298890 tPrint;      // 0x128
    Function_141298890 tParse;      // 0x150

    VarBase_141298890(const Key_141298890& tName, const Key_141298890& tHelp, const Text_141298890& tType, const Text_141298890& tKind, int nFlags);
};

// 0x0000000141298890
VarBase_141298890::VarBase_141298890(const Key_141298890& tNewName, const Key_141298890& tNewHelp, const Text_141298890& tNewType, const Text_141298890& tNewKind, int nNewFlags)
    : tVtbl(g_000000014170A5C8), tName(tNewName), tHelp(tNewHelp), tType(tNewType), tKind(tNewKind), nFlags(nNewFlags),
      nUnknownAC(0), nUnknownB0(0), nMode(1)
{
    tStats.dAverage = 0;
    tStats.dMin = 0;
    tStats.dMax = 0;
    tStats.dTotal = 0;
}
