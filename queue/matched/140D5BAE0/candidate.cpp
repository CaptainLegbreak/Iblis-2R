typedef int FMOD_RESULT;

struct Target_140D5BAE0
{
    unsigned long long nChannel;    // 0x00
};

struct Counter_140D5BAE0
{
    char pad_0000[0x8];             // 0x00
    volatile int nCount;            // 0x08
};

struct Block_140D5BAE0
{
    char pad_0000[0x8];             // 0x00
    Counter_140D5BAE0* pCounter;    // 0x08
    Target_140D5BAE0* pTarget;      // 0x10
};

struct Handle_140D5BAE0
{
    Block_140D5BAE0* pBlock;        // 0x00
};

inline bool IsExpired_140D5BAE0(Block_140D5BAE0* pBlock)
{
    return pBlock->pCounter ? pBlock->pCounter->nCount == 0 : true;
}

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
const char* FMOD_ErrorString(FMOD_RESULT errcode);   // 0x0000000140D57D50
int sub_0000000140D81310(unsigned long long nHandle, bool* pResult);   // 0x0000000140D81310
int sub_0000000140D7F6D0(unsigned long long nHandle, bool* pPlaying);   // 0x0000000140D7F6D0

// Whether an audio instance is playing and not paused. A stolen or invalid channel counts as not playing.
// 0x0000000140D5BAE0
bool sub_0000000140D5BAE0(void* pContext, Handle_140D5BAE0* pHandle)
{
    if (!pHandle->pBlock || IsExpired_140D5BAE0(pHandle->pBlock))
        return false;
    Target_140D5BAE0* pTarget = pHandle->pBlock->pTarget;
    if (!pTarget || !pTarget->nChannel)
        return false;
    bool bPlaying = false;
    bool bPaused = false;
    FMOD_RESULT nResult = sub_0000000140D81310(pTarget->nChannel, &bPlaying);
    if (nResult == 0xB || nResult == 0x24)
        return false;
    nResult = sub_0000000140D7F6D0(pTarget->nChannel, &bPaused);
    if (nResult != 0)
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "Could not determine if AudioInstance is playing", FMOD_ErrorString(nResult));
    return bPlaying && !bPaused;
}
