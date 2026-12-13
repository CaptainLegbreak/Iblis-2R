struct Stage_140CD5290
{
    unsigned char aUnknown00[0xA8];
    void* pHandler;                     // 0xA8
};

struct Source_140CD5290
{
    Stage_140CD5290* pStage;
};

struct Owner_140CD5290
{
    unsigned char aUnknown000[0x200];
    Source_140CD5290* pSource;          // 0x200
    int nMode;                          // 0x208
};

struct Settings_140CD5290
{
    unsigned char aUnknown00[0x0A];
    bool bOverride;                     // 0x0A
    unsigned char nLevel;               // 0x0B
};

struct Request_140CD5290
{
    unsigned char aUnknown00[0x10];
    Settings_140CD5290* pSettings;      // 0x10
};

// 0x0000000140CD5290
int sub_0000000140CD5290(Owner_140CD5290* pOwner, Request_140CD5290* pRequest)
{
    if (pOwner->nMode != 1 && pOwner->pSource && pOwner->pSource->pStage && pOwner->pSource->pStage->pHandler)
    {
        if (!pRequest->pSettings)
            return 3;
        if (pRequest->pSettings->bOverride)
            return static_cast<int>(reinterpret_cast<long long>(pOwner->pSource->pStage->pHandler));
    }
    if (pRequest->pSettings)
    {
        const int nLevel = pRequest->pSettings->nLevel;
        if (nLevel < 1)
            return 1;
        return nLevel > 3 ? 3 : nLevel;
    }
    return 3;
}
