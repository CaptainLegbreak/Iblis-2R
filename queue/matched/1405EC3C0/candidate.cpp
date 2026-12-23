extern float g_0000000141EDE590; // 0x0000000141EDE590
int sub_00000001400AB7F0(const char* szName);   // 0x00000001400AB7F0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530

struct Sounds_1405EC3C0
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
// 0x00000001405EC3C0
void sub_00000001405EC3C0(Sounds_1405EC3C0* pSounds, int* pEvent)
{
    if (g_0000000141EDE590 > 0.0f)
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
        int nSoundId = sub_00000001400AB7F0((const char*)pSound);
        if (nSoundId)
            sub_000000014010F530(nSoundId, nullptr, nullptr, nullptr, false);
    }
}
