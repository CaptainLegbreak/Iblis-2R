// A lambda's body: counts a skill entry with 0x14024B450; when it counts, fills a record (skill id, count, level,
// the skill row's byte 0x2D8), adds 0x14024A9A0's value to the owner's total for skills flagged 4, and appends the
// record to the captured list with 0x1404721E0.
struct Record_1401B7560
{
    char gap00[0x24];
    unsigned int dwFlags;                   // 0x24
    char gap28[0x2D8 - 0x28];
    unsigned char nByte2D8;                 // 0x2D8
    char gap2D9[0x2EC - 0x2D9];
};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs actual fullsubmitted06CD90 definition returns canonical Record_1401B7560*, older weakvoid declarations lose known typed record.

struct Game_14046FCA0;
struct SkillEntry_14046FCA0
{
    short* pSkillId;                        // 0x00
    void* p08;                              // 0x08
    int nLevel;                             // 0x10
};
int sub_000000014024B450(Game_14046FCA0* pGame, SkillEntry_14046FCA0* pEntry, unsigned char nFlag, int nZero);   // 0x000000014024B450
int sub_000000014024A9A0(Game_14046FCA0* pGame, int nSkillId);   // 0x000000014024A9A0

struct Info_14046FCA0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int nSkillId;                           // 0x14
    int nCount;                             // 0x18
    int nLevel;                             // 0x1C
    int n20;                                // 0x20
    unsigned char nByte24;                  // 0x24
    unsigned char nByte25;                  // 0x25
};
struct InfoList_14046FCA0;
void sub_00000001404721E0(InfoList_14046FCA0* pList, Info_14046FCA0* pInfo);   // 0x00000001404721E0

struct Owner_14046FCA0
{
    char gap00[0x1C];
    unsigned char nFlag;                    // 0x1C
    char gap1D[0x6C - 0x1D];
    int nTotal;                             // 0x6C
};

struct Closure_14046FCA0
{
    Game_14046FCA0** ppGame;                // 0x00
    Owner_14046FCA0* pOwner;                // 0x08
    unsigned char* pVersion;                // 0x10
    InfoList_14046FCA0* pList;              // 0x18

    void operator()(SkillEntry_14046FCA0* pEntry) const;
};

// 0x000000014046FCA0
void Closure_14046FCA0::operator()(SkillEntry_14046FCA0* pEntry) const
{
    int nCount = sub_000000014024B450(*ppGame, pEntry, pOwner->nFlag, 0);
    if (nCount <= 0)
        return;
    int nSkillId = 0;
    Info_14046FCA0 tInfo;
    tInfo.p00 = (void*)(long long)nSkillId;
    tInfo.p08 = (void*)(long long)nSkillId;
    tInfo.n10 = (int)0x80000000;
    tInfo.n20 = nSkillId;
    tInfo.nByte24 = 0;
    tInfo.nByte25 = 0;
    tInfo.nCount = nCount;
    if (pEntry)
        nSkillId = *pEntry->pSkillId;
    tInfo.nLevel = pEntry ? pEntry->nLevel : 0;
    tInfo.nSkillId = nSkillId;
    Record_1401B7560* pRecord = sub_0000000140067390(*pVersion, nSkillId);
    if (pRecord)
    {
        tInfo.nByte24 = pRecord->nByte2D8;
        if (pRecord->dwFlags & 4)
        {
            int nValue = sub_000000014024A9A0(*ppGame, nSkillId);
            pOwner->nTotal += nValue;
        }
    }
    sub_00000001404721E0(pList, &tInfo);
}
