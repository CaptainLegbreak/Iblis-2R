// 0x00000001409D0F60  waits briefly on the object's event, then returns pointers to four of its parts (the last two only when present)

extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* hHandle, unsigned long nMilliseconds, int bAlertable);

struct Parts_1409D0F60
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
    void* pThird;                                    // +0x10
    void* pFourth;                                   // +0x18
};

struct Source_1409D0F60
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

struct Reader_1409D0F60
{
    Parts_1409D0F60 GetParts(Source_1409D0F60* pSource);
};

// 0x00000001409D0F60
Parts_1409D0F60 Reader_1409D0F60::GetParts(Source_1409D0F60* pSource)
{
    if (pSource->hEvent)
        WaitForSingleObjectEx(pSource->hEvent, 1000, 1);
    Parts_1409D0F60 tParts;
    tParts.pFirst = pSource->aFirst;
    tParts.pSecond = pSource->aSecond;
    tParts.pThird = pSource->pThird ? pSource->aThird : nullptr;
    tParts.pFourth = pSource->pFourth ? pSource->aFourth : nullptr;
    return tParts;
}
