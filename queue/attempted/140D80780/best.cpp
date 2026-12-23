struct System;
struct ChannelReal
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual int SetMinMaxDistance();        // 0x100
    char unk0x08[0x40];
    unsigned int nMode;                     // 0x48  0x10: placed in the world, 0x4700000: a rolloff of its own
};
struct Channel
{
    char unk0x000[0x80];
    System* pSystem;                        // 0x080
    int nReals;                             // 0x088
    ChannelReal* apReal[16];                // 0x090
    unsigned int nHandle;                   // 0x110
    unsigned int nFlags;                    // 0x114
    char unk0x118[0x7C];
    float fVolume;                          // 0x194
    char unk0x198[0x98];
    float fMinDistance;                     // 0x230
    float fMaxDistance;                     // 0x234
    char unk0x238[0x68];

    int SetMinMaxDistance(float fMin, float fMax);
};
struct System
{
    char unk0x0000[0x08];
    System* pNext;                          // 0x0008 (the next system's link)
    char unk0x0010[0x238];
    int nChannels;                          // 0x0248
    char unk0x024C[4];
    Channel* pChannels;                     // 0x0250
    char unk0x0258[0x9168];
    void* pfnRolloff;                       // 0x93C0
    char unk0x93C8[0x1DC];
    unsigned int nIndex;                    // 0x95A4
};
struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System* NextSystem(System* pSystem)
{
    System* pLink = pSystem->pNext;
    return pLink ? reinterpret_cast<System*>(reinterpret_cast<char*>(pLink) - 8) : nullptr;
}
// Finds a handle's channel: the system's index in the top 4 bits, the channel's in bits 16 to 27, its use in the low 16.
inline int FindChannel(unsigned int nHandle, Channel** ppChannel)
{
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nSystem = nHandle >> 28;
    if ((nHandle & 0xFFFF) != 0)
    {
        System* pHead = static_cast<System*>(g_0000000141998658->pFirst);
        for (System* pSystem = NextSystem(pHead); pSystem != pHead; pSystem = NextSystem(pSystem))
        {
            if (pSystem->nIndex == nSystem)
            {
                Channel* pChannels = pSystem->pChannels;
                if (pChannels == nullptr)
                    return 0x4F;
                if (static_cast<int>(nIndex) >= pSystem->nChannels)
                    return 0x24;
                Channel* pChannel = &pChannels[nIndex];
                if ((nHandle & 0xFFFF) != 0xFFFF && pChannel->nHandle != nHandle)
                    return static_cast<unsigned int>((pChannel->nHandle & 0xFFFF) - (nHandle & 0xFFFF)) >= 2 ? 0xB : 0x24;
                *ppChannel = pChannel;
                return 0;
            }
        }
    }
    return 0x24;
}
int sub_0000000140D985A0(Channel* pChannel, int n2, int n3);   // 0x0000000140D985A0
int sub_0000000140D99380(Channel* pChannel, float fVolume, int nFlags);   // 0x0000000140D99380

inline int Channel::SetMinMaxDistance(float fMin, float fMax)
{
    if (!apReal[0])
        return 0x24;
    const unsigned int nMode = apReal[0]->nMode;
    if (!(nMode & 0x10))
        return 0x2F;
    if (fMin < 0.0f || fMax < 0.0f || fMin > fMax)
        return 0x25;
    int nResult = 0;
    if (fMinDistance != fMin || fMaxDistance != fMax)
    {
        fMinDistance = fMin;
        fMaxDistance = fMax;
        if (!(nMode & 0x4700000) && !pSystem->pfnRolloff)
        {
            for (int i = 0; i < nReals; ++i)
            {
                const int nReal = apReal[i]->SetMinMaxDistance();
                if (nResult == 0)
                    nResult = nReal;
            }
            nFlags |= 0x10;
        }
        else
        {
            nFlags |= 0x10;
            if (!(nFlags & 0x100))
            {
                nResult = sub_0000000140D985A0(this, 0, 0);
                if (nResult != 0)
                    return nResult;
            }
            nResult = sub_0000000140D99380(this, fVolume, 0);
        }
    }
    return nResult;
}

// FMOD::Channel::set3DMinMaxDistance.
// 0x0000000140D80780
int sub_0000000140D80780(unsigned long long nHandle, float fMin, float fMax)
{
    Channel* pChannel;
    int nResult = FindChannel(static_cast<unsigned int>(nHandle), &pChannel);
    if (nResult != 0)
        return nResult;
    nResult = pChannel->SetMinMaxDistance(fMin, fMax);
    return nResult;
}
