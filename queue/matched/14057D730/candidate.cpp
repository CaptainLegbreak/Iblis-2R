extern float g_0000000141DEF328; // 0x0000000141DEF328
int sub_000000014009AA70(const char* szName);   // 0x000000014009AA70
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

struct Sounds_14057D730
{
    char pad0[8];
    void* pFirst;            // 0x08
    char pad10[0x50 - 0x10];
    void* pSecond;           // 0x50
    char pad58[0x98 - 0x58];
    void* pThird;            // 0x98
    char padA0[0xE0 - 0xA0];
    void* pFourth;           // 0xE0
};

// Plays the sound for events 101 to 104 when sound is on.
// 0x000000014057D730
void sub_000000014057D730(Sounds_14057D730* pSounds, int* pEvent)
{
    if (g_0000000141DEF328 > 0.0f)
    {
        void* pSound;
        switch (*pEvent)
        {
        case 101:
            pSound = pSounds->pFirst;
            break;
        case 102:
            pSound = pSounds->pSecond;
            break;
        case 103:
            pSound = pSounds->pThird;
            break;
        case 104:
            pSound = pSounds->pFourth;
            break;
        default:
            return;
        }
        int nSoundId = sub_000000014009AA70((const char*)pSound);
        if (nSoundId)
            sub_00000001400F0180(nSoundId, nullptr, nullptr, nullptr, false);
    }
}
