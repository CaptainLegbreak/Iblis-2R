// Full primary Missile.cpp1898; modern nullable lookup retained. Labelled unsigned local class-id bits; fixes prior unsafe unconditional null version read.
struct Record_1400C5F30;
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
// iblis: differs the context is the unit's table version byte

struct Record_1400C5F30
{
    char unk0x00[0x4E];
    short nIndex;                           // 0x4E, negative for none
    char unk0x50[0x90 - 0x50];
    int nA;                             // 0x90
};

struct Unit_14010DA70
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1BD - 0x08];
    unsigned char nVersion;                 // 0x1BD
};

void sub_0000000140101E70(Unit_14010DA70* pUnit, int nIndex, int nA, int nMode, int nFlags);   // 0x0000000140101E70
// iblis: differs the same object under the type this unit uses

inline int GetClassId_14010DA70(Unit_14010DA70* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}

inline const int& MaxValue(const int&a,const int&b){return a<b?b:a;}
// Looks up the unit's class record; when it names a skill (0x4E), applies it at the record's level (0x90, at least 1).
// 0x000000014010DA70
int sub_000000014010DA70(Unit_14010DA70* pUnit)
{
    unsigned char version; unsigned classId; if(!pUnit){version=0;classId=~0u;}else{version=pUnit->nVersion;classId=(unsigned)pUnit->dwClassId;}
    Record_1400C5F30* pRecord = sub_00000001400C5F30(version,(int)classId);
    if (!(pRecord && pRecord->nIndex >= 0)) return 1;
    int nA = MaxValue(pRecord->nA,1);
    sub_0000000140101E70(pUnit, pRecord->nIndex, nA, 2, 0);
    return 1;
}
