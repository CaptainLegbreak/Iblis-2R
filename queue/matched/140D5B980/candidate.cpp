typedef int FMOD_RESULT;

struct Target_140D5B980
{
    unsigned long long nChannel;    // 0x00
    char pad_0008[0xC];
    int nState;                     // 0x14
};

struct Counter_140D5B980
{
    char pad_0000[0x8];             // 0x00
    volatile int nCount;            // 0x08
};

struct Block_140D5B980
{
    char pad_0000[0x8];             // 0x00
    Counter_140D5B980* pCounter;    // 0x08
    Target_140D5B980* pTarget;      // 0x10
};

struct Handle_140D5B980
{
    Block_140D5B980* pBlock;        // 0x00
};

inline bool IsExpired_140D5B980(Block_140D5B980* pBlock)
{
    return pBlock->pCounter ? pBlock->pCounter->nCount == 0 : true;
}

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
const char* FMOD_ErrorString(FMOD_RESULT errcode);   // 0x0000000140D57D50
int sub_0000000140D81910(unsigned long long nHandle, void** ppUserData);   // 0x0000000140D81910
int sub_0000000140D7F510(unsigned long long nHandle);   // 0x0000000140D7F510

// Stops an audio instance's channel and forgets it; a channel already stolen counts as stopped.
// 0x0000000140D5B980
bool sub_0000000140D5B980(void* pContext, Handle_140D5B980* pHandle)
{
    if (!pHandle->pBlock || IsExpired_140D5B980(pHandle->pBlock))
    {
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "Attempted to stop a invalid/blank AudioInstance");
        return false;
    }
    Target_140D5B980* pTarget = pHandle->pBlock->pTarget;
    if (!pTarget || !pTarget->nChannel)
        return true;
    pTarget->nState = 0;
    void* pUserData;
    FMOD_RESULT nResult = sub_0000000140D81910(pTarget->nChannel, &pUserData);
    if (nResult != 0)
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "Failed to get UserData on Stop:", FMOD_ErrorString(nResult));
    nResult = sub_0000000140D7F510(pTarget->nChannel);
    if (nResult != 0 && nResult != 0xB)
    {
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "Failed to stop AudioInstance:", FMOD_ErrorString(nResult));
        return false;
    }
    pTarget->nChannel = 0;
    return true;
}
