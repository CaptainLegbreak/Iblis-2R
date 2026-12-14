// 0x0000000140D99550  sets a clamped level in [-1, 1] on every channel of a voice and returns the first error.

struct Channel_140D99550
{
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual void v60() = 0; virtual void v68() = 0; virtual void v70() = 0; virtual void v78() = 0;
    virtual void v80() = 0; virtual void v88() = 0;
    virtual int SetLevel(float fLevel, float fScale) = 0;   // 0x90
    char pad0x08[0x40];
    unsigned int nFlags;            // 0x48
};

struct Voice_140D99550
{
    char pad0x000[0x88];
    int nChannels;                  // 0x88
    char pad0x08C[0x04];
    Channel_140D99550* apChannels[0x11];  // 0x90
    int nState;                     // 0x118
    char pad0x11C[0x80];
    float fLevel;                   // 0x19C
};

// 0x0000000140D99550
int sub_0000000140D99550(Voice_140D99550* pVoice, float fLevel)
{
    Channel_140D99550** ppChannel = pVoice->apChannels;
    int nResult = 0;
    if (*ppChannel == nullptr)
        return 0x24;
    float fLow = -1.0f > fLevel ? -1.0f : fLevel;
    float fClamped = 1.0f < fLow ? 1.0f : fLow;
    pVoice->nState = nResult;
    pVoice->fLevel = fClamped;
    if ((*ppChannel)->nFlags & 0x10)
        return 0;
    for (int i = 0; i < pVoice->nChannels; ++i)
    {
        int nError = (*ppChannel)->SetLevel(fClamped, 1.0f);
        if (nResult == 0)
            nResult = nError;
        ++ppChannel;
    }
    return nResult;
}
