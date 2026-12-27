// Sets a file sink's configuration record to its defaults: the current folder, an 8 KB buffer, no names, no limits.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit says that pData is the buffer below
    char aBuffer[16];                       // 0x18
};

struct Limits_140751C10
{
    long long nLimit;                       // 0x00
    int nCount;                             // 0x08
    int nMode;                              // 0x0C
    int n10;                                // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Options_140751C10
{
    String_1400357E0 t00;                   // 0x00
    String_1400357E0 t28;                   // 0x28
    String_1400357E0 t50;                   // 0x50
    bool b78;                               // 0x78
    bool b79;                               // 0x79
    long long nLimit;                       // 0x80
    int nCount;                             // 0x88
    int nMode;                              // 0x8C
    void* p90;                              // 0x90
    void* p98;                              // 0x98
};

struct Config_140751C10
{
    unsigned long long nCallback;           // 0x00: a tagged pointer, bit 0 set
    char _unk0x08[0x20];
    String_1400357E0 tFolder;               // 0x28
    int nBufferSize;                        // 0x50
    bool b54;                               // 0x54
    Options_140751C10 tOptions;             // 0x58
    Limits_140751C10 tLimits;               // 0xF8
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline void InitString(String_1400357E0* pString)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0x800000000000000F;
    pString->pData[0] = 0;
}

inline void InitOptions(Options_140751C10* pOptions)
{
    InitString(&pOptions->t00);
    InitString(&pOptions->t28);
    InitString(&pOptions->t50);
    pOptions->b78 = true;
    pOptions->b79 = false;
    pOptions->nLimit = -1;
    pOptions->nCount = 4;
    pOptions->nMode = 1;
    pOptions->p90 = nullptr;
    pOptions->p98 = nullptr;
}

inline void InitLimits(Limits_140751C10* pLimits)
{
    pLimits->nLimit = -1;
    pLimits->nCount = 4;
    pLimits->nMode = 1;
    pLimits->n10 = 0;
    pLimits->p18 = nullptr;
    pLimits->p20 = nullptr;
}

// 0x0000000140751C10
Config_140751C10* sub_0000000140751C10(Config_140751C10* pConfig)
{
    pConfig->nCallback = 1;
    sub_000000014005CDB0(&pConfig->tFolder, "./", 2);
    pConfig->nBufferSize = 0x2000;
    pConfig->b54 = true;
    InitOptions(&pConfig->tOptions);
    InitLimits(&pConfig->tLimits);
    return pConfig;
}
