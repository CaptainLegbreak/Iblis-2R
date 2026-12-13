extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Text_1407C9F30
{
    char* pBuffer;
    long long nLength;

    void Clear()
    {
        *pBuffer = 0;
        nLength = 0;
    }
};

struct SaveMount_1407C9F30
{
    const char* szName;         // 0x00
    char aUnknown08[0x30];
    Text_1407C9F30 tPath;       // 0x38
    char aUnknown48[0x338];
    volatile long nUnmounted;   // 0x380
};

// 0x00000001407C9F30
bool sub_00000001407C9F30(SaveMount_1407C9F30* pMount)
{
    sub_0000000140BD1C10("SaveSystem", 4, "<>", 0, "Unmounting %s", pMount->szName);
    _InterlockedExchange(&pMount->nUnmounted, 1);
    pMount->tPath.Clear();
    return true;
}
