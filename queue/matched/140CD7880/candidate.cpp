typedef int FMOD_RESULT;

struct Target_140CD7880
{
    unsigned long long nChannel;    // 0x00
};

struct Counter_140CD7880
{
    char pad_0000[0x8];             // 0x00
    volatile int nCount;            // 0x08
};

struct Block_140CD7880
{
    char pad_0000[0x8];             // 0x00
    Counter_140CD7880* pCounter;    // 0x08
    Target_140CD7880* pTarget;      // 0x10
};

struct Handle_140CD7880
{
    Block_140CD7880* pBlock;        // 0x00
};

inline bool IsExpired_140CD7880(Block_140CD7880* pBlock)
{
    return pBlock->pCounter ? pBlock->pCounter->nCount == 0 : true;
}

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
const char* FMOD_ErrorString(FMOD_RESULT errcode);   // 0x0000000140CD3AF0
int sub_0000000140CFD040(unsigned long long nHandle, bool* pResult);   // 0x0000000140CFD040
int sub_0000000140CFB400(unsigned long long nHandle, bool* pPlaying);   // 0x0000000140CFB400

// Whether an audio instance is playing and not paused. A stolen or invalid channel counts as not playing.
// 0x0000000140CD7880
bool sub_0000000140CD7880(void* pContext, Handle_140CD7880* pHandle)
{
    if (!pHandle->pBlock || IsExpired_140CD7880(pHandle->pBlock))
        return false;
    Target_140CD7880* pTarget = pHandle->pBlock->pTarget;
    if (!pTarget || !pTarget->nChannel)
        return false;
    bool bPlaying = false;
    bool bPaused = false;
    FMOD_RESULT nResult = sub_0000000140CFD040(pTarget->nChannel, &bPlaying);
    if (nResult == 0xB || nResult == 0x24)
        return false;
    nResult = sub_0000000140CFB400(pTarget->nChannel, &bPaused);
    if (nResult != 0)
        sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", "Could not determine if AudioInstance is playing", FMOD_ErrorString(nResult));
    return bPlaying && !bPaused;
}
