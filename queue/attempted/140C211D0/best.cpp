struct OptionalInt_140C211D0
{
    int nValue;
    bool bHasValue;
};

inline bool operator==(const OptionalInt_140C211D0& tLeft, const OptionalInt_140C211D0& tRight)
{
    if (tLeft.bHasValue && tRight.bHasValue)
        return tLeft.nValue == tRight.nValue;
    return tLeft.bHasValue == tRight.bHasValue;
}

struct Settings_140C211D0
{
    unsigned long long nId;          // 0x00
    unsigned char nFirst;            // 0x08
    unsigned char nSecond;           // 0x09
    unsigned char aUnknown0A[2];
    OptionalInt_140C211D0 tOption;   // 0x0C
};

struct World_140C211D0
{
    unsigned char aUnknown0000[0xBBD8];
    Settings_140C211D0 tSettings;    // 0xBBD8
};

struct Owner_140C211D0
{
    void* pVtbl;
    World_140C211D0* pWorld;         // 0x08
};

struct Key_140C211D0
{
    unsigned char aUnknown00[0x10];
    unsigned long long nOwnerId;     // 0x10
    unsigned char aUnknown18[0x10];
    unsigned long long nSettingsId;  // 0x28
    unsigned char nFirst;            // 0x30
    unsigned char nSecond;           // 0x31
    unsigned char aUnknown32[2];
    OptionalInt_140C211D0 tOption;   // 0x34
};

inline bool Matches_140C211D0(const Settings_140C211D0& tSettings, const Key_140C211D0& tKey)
{
    return tKey.nSettingsId == tSettings.nId
        && tKey.nFirst == tSettings.nFirst
        && tKey.nSecond == tSettings.nSecond
        && tSettings.tOption == tKey.tOption;
}

// True when the key no longer matches the owner id or the world's current settings.
// 0x0000000140C211D0
bool sub_0000000140C211D0(Owner_140C211D0* pOwner, Key_140C211D0* pKey, const unsigned long long* pnOwnerId)
{
    if (pKey->nOwnerId != *pnOwnerId || !Matches_140C211D0(pOwner->pWorld->tSettings, *pKey))
        return true;
    return false;
}
