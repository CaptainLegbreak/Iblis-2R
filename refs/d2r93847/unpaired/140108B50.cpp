// 0x0000000140108B50  Source/D2Client/Unit/UnitSnd.cpp
// Adapted from Iblis-Codex UNITSND_PlayHitSound (1.14d 0x004CC410): plays a unit's get-hit sounds (louder for the
// local player), then the monster's hit/death sound from MonSounds.txt or the player's from the class sound table,
// and stamps the sound tick. D2R reads the last hit class through an accessor, plays the extra sounds of sound 745
// without delay, and releases the monster sfx with one call.

struct D2UnitStrc
{
    char _unk0x00[0xC8];
    int dwSfxTicks;                                  // +0xC8
};

struct D2MonSoundsTxt
{
    char _unk0x00[0x34];
    int dwHitSound;                                  // +0x34
    int dwHitDelay;                                  // +0x38
    int dwDeathSound;                                // +0x3C
    int dwDeaDelay;                                  // +0x40
};

struct D2UnitSndPlayerStrc
{
    int nGetHitSound;                                // +0x00
    int nDeathSound;                                 // +0x04
};

extern D2UnitSndPlayerStrc* g_00000001422A5920[8];   // 0x00000001422A5920
extern int g_0000000142A47654;   // 0x0000000142A47654

int sub_0000000140108AD0(D2UnitStrc* pUnit);   // 0x0000000140108AD0
int sub_000000014034A2F0(D2UnitStrc* pUnit);   // 0x000000014034A2F0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void sub_0000000140108560(D2UnitStrc* pUnit, int nHitClass, int nMode, int* pSound1, int* pSound2);   // 0x0000000140108560
void* sub_00000001401A0780(int nValue, D2UnitStrc* pUnit, int nDelay, int a4, bool a5);   // 0x00000001401A0780
// iblis: differs this caller passes the unit (rdx) and a delay (r8d) and uses the returned sound handle
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
void sub_000000014019F900(void* hSound, int nValue);   // 0x000000014019F900
void sub_00000001401083A0(D2UnitStrc* pUnit);   // 0x00000001401083A0
D2MonSoundsTxt* sub_0000000140108990(D2UnitStrc* pUnit);   // 0x0000000140108990
int sub_00000001401A0CF0(D2UnitStrc* pUnit);   // 0x00000001401A0CF0
unsigned int sub_00000001401084E0(D2UnitStrc* pUnit);   // 0x00000001401084E0
int sub_000000014008AF50();   // 0x000000014008AF50

static inline D2UnitSndPlayerStrc* UNITSND_GetPlayerSoundRecord(unsigned int nClassId)
{
    if (nClassId >= 8)
    {
        return nullptr;
    }

    return g_00000001422A5920[nClassId];
}

// 0x0000000140108B50
void sub_0000000140108B50(D2UnitStrc* pUnit, int nMode)
{
    const int nType = sub_0000000140108AD0(pUnit);
    const int nHitClass = sub_000000014034A2F0(pUnit);
    if (nType == 1 && STATES_CheckState(pUnit, 146))
    {
        return;
    }

    int nSound1;
    int nSound2;
    sub_0000000140108560(pUnit, nHitClass, nMode, &nSound1, &nSound2);
    void* hSound = sub_00000001401A0780(nSound1, pUnit, 0, 0, false);
    sub_00000001401A0780(nSound2, pUnit, 0, 0, false);
    if (hSound && pUnit == sub_000000014009A480_GetPlayer(sub_000000014008B2D0()))
    {
        sub_000000014019F900(hSound, 0xFF);
    }

    if (nType == 1 && !nMode)
    {
        sub_00000001401083A0(pUnit);
    }

    if (STATES_CheckState(pUnit, 1))
    {
        return;
    }
    if ((nHitClass & 0xF0) == 0xA0)
    {
        return;
    }

    if (nType == 1)
    {
        D2MonSoundsTxt* pMonSoundsTxtRecord = sub_0000000140108990(pUnit);
        if (pMonSoundsTxtRecord)
        {
            int nSound;
            int nDelay;
            if (nMode == 3 || nMode == 0xD)
            {
                if (sub_00000001401A0CF0(pUnit))
                {
                    goto done;
                }
                nSound = pMonSoundsTxtRecord->dwHitSound;
                nDelay = pMonSoundsTxtRecord->dwHitDelay;
            }
            else
            {
                nSound = pMonSoundsTxtRecord->dwDeathSound;
                nDelay = pMonSoundsTxtRecord->dwDeaDelay;
            }

            if (nSound)
            {
                sub_00000001401A0780(nSound, pUnit, nDelay, 0, false);
                if (nSound == 0x2E9)
                {
                    sub_00000001401A0780(nSound + 1, pUnit, 0, 0, false);
                    sub_00000001401A0780(nSound + 2, pUnit, 0, 0, false);
                }
            }
        }
    }
    else if (nType == 0)
    {
        D2UnitSndPlayerStrc* pRecord = UNITSND_GetPlayerSoundRecord(sub_00000001401084E0(pUnit));
        if (pRecord)
        {
            int nSound;
            int nArg;
            if (nMode == 4 || nMode == 0x13)
            {
                if (sub_00000001401A0CF0(pUnit))
                {
                    goto done;
                }
                nSound = pRecord->nGetHitSound;
                nArg = 2;
            }
            else
            {
                nSound = pRecord->nDeathSound;
                nArg = 1;
            }

            if (nSound)
            {
                sub_00000001401A0780(nSound, pUnit, nArg, 0, false);
            }
        }
    }

done:
    pUnit->dwSfxTicks = sub_000000014008AF50();
    g_0000000142A47654 = sub_000000014008AF50();
}
