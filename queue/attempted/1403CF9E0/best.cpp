// Uses the unit's next locked skill step: finds the skill among the class record's eight and, while the game's
// difficulty still allows one, runs it and advances the per-class step (0, 1, 2).
struct Unit
{
    int nType;                  // 0x00
    int nClass;                 // 0x04
    char pad_0008[0x1B5];
    unsigned char nVersion;     // 0x1BD
};
struct Game
{
    char pad_0000[0x18FC8];
    int nStepsLost;             // 0x18FC8
    char pad_18FCC[0xC];
    int aSteps[3];              // 0x18FD8
};
struct Record_14006CAE0
{
    char pad_0000[0x1C4];
    short aSkills[8];           // 0x1C4
};
struct Request
{
    char pad_0000[0x1CC];
    short nSkill;               // 0x1CC
    char pad_01CE[0xA];
    unsigned char nMode;        // 0x1D8
};

Record_14006CAE0* sub_000000014006CAE0(unsigned char, int);   // 0x000000014006CAE0
int UseSkill(Game*, Unit*, unsigned char, int, Unit*, int, int, unsigned char);   // 0x000000014042C430

inline bool HasSkill(Unit* pUnit, int nSkill)
{
    if (!pUnit || pUnit->nType != 1)
        return false;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, pUnit->nClass);
    if (!pRecord)
        return false;
    for (int i = 0; i < 8; ++i)
        if (pRecord->aSkills[i] == nSkill)
            return true;
    return false;
}

// 0x00000001403CF9E0
int sub_00000001403CF9E0(Game* pGame, Unit* pUnit, Request* pRequest)
{
    const int nSkill = pRequest->nSkill;
    const unsigned char nMode = pRequest->nMode;
    if (!HasSkill(pUnit, nSkill))
        return 0;
    const unsigned int nSteps = 3 - pGame->nStepsLost;
    if (nSteps == 0)
        return 0;
    const long long nIndex = (short)pUnit->nClass;
    if ((unsigned int)((int)nIndex - 0x2E9) < 3)
    {
        int& nStep = ((int*)((char*)pGame + 0x18434))[nIndex];
        if (nStep == 0)
        {
            if (!UseSkill(pGame, pUnit, nMode, nSkill, nullptr, 0, 0, 0))
                return 0;
            nStep = 1;
            return 1;
        }
        if (nSteps <= 1 || nStep != 1)
            return 0;
        if (!UseSkill(pGame, pUnit, nMode, nSkill, nullptr, 0, 0, 0))
            return 0;
        nStep = 2;
        return 1;
    }
    return 0;
}
