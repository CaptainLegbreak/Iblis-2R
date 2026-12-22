// A lambda's body: counts a skill entry with 0x1402924A0; when it counts, fills a record (skill id, count, level,
// the skill row's byte 0x2D8), adds 0x1402919F0's value to the owner's total for skills flagged 4, and appends the
// record to the captured list with 0x1404BDF80.
struct Record_1401B7560
{
    char gap00[0x24];
    unsigned int dwFlags;                   // 0x24
    char gap28[0x2D8 - 0x28];
    unsigned char nByte2D8;                 // 0x2D8
    char gap2D9[0x2EC - 0x2D9];
};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs actual fullsubmitted06CD90 definition returns canonical Record_1401B7560*, older weakvoid declarations lose known typed record.

struct Game_1404BBA00;
struct SkillEntry_1404BBA00
{
    short* pSkillId;                        // 0x00
    void* p08;                              // 0x08
    int nLevel;                             // 0x10
};
int sub_00000001402924A0(Game_1404BBA00* pGame, SkillEntry_1404BBA00* pEntry, unsigned char nFlag, int nZero);   // 0x00000001402924A0
int sub_00000001402919F0(Game_1404BBA00* pGame, int nSkillId);   // 0x00000001402919F0

struct Info_1404BBA00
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
struct InfoList_1404BBA00;
void sub_00000001404BDF80(InfoList_1404BBA00* pList, Info_1404BBA00* pInfo);   // 0x00000001404BDF80

struct Owner_1404BBA00
{
    char gap00[0x1C];
    unsigned char nFlag;                    // 0x1C
    char gap1D[0x6C - 0x1D];
    int nTotal;                             // 0x6C
};

struct Closure_1404BBA00
{
    Game_1404BBA00** ppGame;                // 0x00
    Owner_1404BBA00* pOwner;                // 0x08
    unsigned char* pVersion;                // 0x10
    InfoList_1404BBA00* pList;              // 0x18

    void operator()(SkillEntry_1404BBA00* pEntry) const;
};

// 0x00000001404BBA00
void Closure_1404BBA00::operator()(SkillEntry_1404BBA00* pEntry) const
{
    int nCount = sub_00000001402924A0(*ppGame, pEntry, pOwner->nFlag, 0);
    if (nCount <= 0)
        return;
    int nSkillId = 0;
    Info_1404BBA00 tInfo;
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
    Record_1401B7560* pRecord = sub_000000014006CD90(*pVersion, nSkillId);
    if (pRecord)
    {
        tInfo.nByte24 = pRecord->nByte2D8;
        if (pRecord->dwFlags & 4)
        {
            int nValue = sub_00000001402919F0(*ppGame, nSkillId);
            pOwner->nTotal += nValue;
        }
    }
    sub_00000001404BDF80(pList, &tInfo);
}
