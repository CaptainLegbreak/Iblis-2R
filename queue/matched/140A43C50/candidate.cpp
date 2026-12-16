// 0x0000000140A43C50  waits briefly on the object's event, then returns pointers to four of its parts (the last two only when present)

extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* hHandle, unsigned long nMilliseconds, int bAlertable);

struct Parts_140A43C50
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
    void* pThird;                                    // +0x10
    void* pFourth;                                   // +0x18
};

struct Source_140A43C50
{
    char aUnk00[0x38];
    void* hEvent;                                    // +0x38
    char aUnk40[0x50];
    char aFirst[0x20];                               // +0x90
    char aSecond[0x38];                              // +0xB0
    char aThird[0x08];                               // +0xE8
    void* pThird;                                    // +0xF0
    char aUnkF8[0x08];
    char aFourth[0x08];                              // +0x100
    void* pFourth;                                   // +0x108
};

struct Reader_140A43C50
{
    Parts_140A43C50 GetParts(Source_140A43C50* pSource);
};

// 0x0000000140A43C50
Parts_140A43C50 Reader_140A43C50::GetParts(Source_140A43C50* pSource)
{
    if (pSource->hEvent)
        WaitForSingleObjectEx(pSource->hEvent, 1000, 1);
    Parts_140A43C50 tParts;
    tParts.pFirst = pSource->aFirst;
    tParts.pSecond = pSource->aSecond;
    tParts.pThird = pSource->pThird ? pSource->aThird : nullptr;
    tParts.pFourth = pSource->pFourth ? pSource->aFourth : nullptr;
    return tParts;
}
