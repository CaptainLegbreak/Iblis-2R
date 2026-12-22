struct Counted_140D5BCD0
{
    void* pVtbl;
    int nUses;                              // 0x08
};

struct Sound_140D5BCD0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual int GetLength(unsigned int* pLength, void* p2, void* p3, void* p4);   // 0x50
    char pad008[0x1C0 - 0x08];
    int nOpenState;                         // 0x1C0
};

struct SoundData_140D5BCD0
{
    char pad00[0x10];
    Sound_140D5BCD0* pSound;                // 0x10
};

int sub_0000000140D7FAF0(void* pChannel, unsigned int* pPosition);   // 0x0000000140D7FAF0

struct Channel_140D5BCD0
{
    void* pHandle;                          // 0x00
    char pad08[0x18 - 0x08];
    float fProgress;                        // 0x18
};

struct Voice_140D5BCD0
{
    char pad00[8];
    Counted_140D5BCD0* pCount;              // 0x08
    Channel_140D5BCD0* pChannel;            // 0x10
    char pad18[0x20 - 0x18];
    SoundData_140D5BCD0* pData;             // 0x20
};

struct VoiceRef_140D5BCD0
{
    Voice_140D5BCD0* p;

    bool IsExpired() const
    {
        Counted_140D5BCD0* pCount = p->pCount;
        return pCount ? pCount->nUses == 0 : true;
    }
};

struct Player_140D5BCD0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual bool IsPlaying();                // 0x1B0

    bool GetProgress(const VoiceRef_140D5BCD0& tVoice, float* pProgress);
};

// 0x0000000140D5BCD0
bool Player_140D5BCD0::GetProgress(const VoiceRef_140D5BCD0& tVoice, float* pProgress)
{
    if (!tVoice.p || tVoice.IsExpired())
        return false;
    Voice_140D5BCD0* pVoice = tVoice.p;
    Sound_140D5BCD0* pSound = pVoice->pData->pSound;
    if (!pSound)
        return false;
    Channel_140D5BCD0* pChannel = pVoice->pChannel;
    if (!pChannel)
        return false;
    if (!IsPlaying())
    {
        *pProgress = pChannel->fProgress;
        return true;
    }
    unsigned int nPosition = 0;
    unsigned int nLength = 0;
    if (sub_0000000140D7FAF0(pChannel->pHandle, &nPosition))
        return false;
    if (pSound->nOpenState != 0 && pSound->nOpenState != 7)
        return false;
    if (pSound->GetLength(&nLength, 0, 0, 0))
        return false;
    float fProgress = (float)nPosition / (float)nLength;
    pChannel->fProgress = fProgress;
    *pProgress = fProgress;
    return true;
}

