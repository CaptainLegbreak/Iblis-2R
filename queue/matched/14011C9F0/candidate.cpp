#include "D2Assert.h"

struct Unit_14010D840;
struct Item_1401414C0;
struct sub_0000000140098180_State;

struct MissileData_14011C9F0
{
    char unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    char unk0x12[0x02];
    float fCurrentFrame;                    // 0x14
};

struct Motion_14011C9F0
{
    int unk0x00;
    int nFirst[3];                          // 0x04
    int nSecond[3];                         // 0x10
};

struct GfxData_14011C9F0
{
    char unk0x00[0x448];
    Motion_14011C9F0* pMotion;              // 0x448
};

struct Object140128690
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    MissileData_14011C9F0* data;            // 0x10
    char gap18[0x60];
    GfxData_14011C9F0* gfx;                // 0x78
    char gap80[0x28];
    sub_0000000140098180_State* pAttachment;      // 0xA8
    char gapB0[0x74];
    unsigned nFlags124;                         // 0x124
    char gap128[0x95];
    unsigned char version;                  // 0x1BD
};

struct Record_1400DD730
{
    char gap[0x32];
    short sound;                            // 0x32
    char gap34[0x48];
    int p0;                                 // 0x7C
    int p1;                                 // 0x80
};

Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
void sub_000000014010D840(void* pKey, Unit_14010D840* pUnit, int bForce);   // 0x000000014010D840
void sub_0000000140098180(sub_0000000140098180_State* pState);   // 0x0000000140098180
void sub_000000014006EEE0(int, int);   // 0x000000014006EEE0
void sub_000000014006EE70(unsigned int, int);   // 0x000000014006EE70
// iblis: differs the unit type is passed as the whole int here, as 0x140119890 does

inline Record_1400DD730* MISSILE_GetMissilesTxtRecordFromUnit(Object140128690* pUnit)
{
    unsigned char nVersion;
    int nClassId;
    if (!pUnit)
    {
        nVersion = 0;
        nClassId = -1;
    }
    else
    {
        nVersion = pUnit->version;
        nClassId = pUnit->classId;
    }
    return sub_00000001400DD730(nVersion, nClassId);
}

inline sub_0000000140098180_State* ResetLight(Object140128690* u)
{
    sub_0000000140098180_State* p = u->pAttachment;
    u->pAttachment = nullptr;
    return p;
}

// MISSILE_CltDoDefault (Iblis-Codex): stops the missile's sound, frees its light and removes it.
__forceinline void MISSILE_CltDoDefault(Object140128690* u)
{
    if (!u)
        return;
    Record_1400DD730* row = sub_00000001400DD730(u->version, u->classId);
    if (row && row->sound >= 0)
    {
        void* sound = sub_00000001401414C0(reinterpret_cast<Unit_14010D840*>(u), row->sound);
        if (sound)
            sub_000000014010D840(sound, reinterpret_cast<Unit_14010D840*>(u), 0);
    }
    sub_0000000140098180_State* light = ResetLight(u);
    if (light)
        sub_0000000140098180(light);
    if (u->nFlags124 & 0x200000)
        sub_000000014006EEE0(u->id, u->type);
    else
        sub_000000014006EE70(u->id, u->type);
}

inline Motion_14011C9F0* GetMotion(Object140128690* pUnit)
{
    if (!pUnit || !pUnit->gfx)
        return nullptr;
    return pUnit->gfx->pMotion;
}

inline void GFXUTIL_SetMotionVectorA(Object140128690* pUnit, int nX, int nY, int nZ)
{
    if (Motion_14011C9F0* pMotion = GetMotion(pUnit))
    {
        pMotion->nFirst[0] = nX << 11;
        pMotion->nFirst[1] = nY << 11;
        pMotion->nFirst[2] = nZ << 11;
    }
}

inline void GFXUTIL_SetMotionVectorB(Object140128690* pUnit, int nX, int nY, int nZ)
{
    if (Motion_14011C9F0* pMotion = GetMotion(pUnit))
    {
        pMotion->nSecond[0] = nX << 11;
        pMotion->nSecond[1] = nY << 11;
        pMotion->nSecond[2] = nZ << 11;
    }
}

inline int UNITS_GetType(Object140128690* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}

inline void MISSILE_SetTotalFrames(Object140128690* pUnit, int nFrames)
{
    if (!pUnit || UNITS_GetType(pUnit) != 3)
        return;
    if (MissileData_14011C9F0* pData = pUnit->data)
    {
        const int nMin = -32768;
        int nLimit = 32767;
        const int& nMax = nLimit;
        const int nClamped = nFrames > nMin ? nFrames : nMin;
        const int nResult = nClamped < nMax ? nClamped : nMax;
        pData->nTotalFrames = (short)nResult;
    }
}

inline void MISSILE_SetCurrentFrame(Object140128690* pUnit, int nFrames)
{
    if (!pUnit || UNITS_GetType(pUnit) != 3)
        return;
    if (MissileData_14011C9F0* pData = pUnit->data)
        pData->fCurrentFrame = (float)(nFrames * 40);
}

// MISSILE_InitMotion (Iblis-Codex): sets a client missile's two motion vectors and its frame count from its record.
// 0x000000014011C9F0
void sub_000000014011C9F0(Object140128690* pMissile)
{
    Record_1400DD730* pRecord = MISSILE_GetMissilesTxtRecordFromUnit(pMissile);
    if (!pRecord)
    {
        MISSILE_CltDoDefault(pMissile);
        return;
    }
    if (pRecord->p1 > 0)
    {
        GFXUTIL_SetMotionVectorA(pMissile, 0, 0, pRecord->p0);
        GFXUTIL_SetMotionVectorB(pMissile, 0, 0, -pRecord->p1);
        const int nFrames = pRecord->p0 / pRecord->p1;
        MISSILE_SetTotalFrames(pMissile, nFrames);
        MISSILE_SetCurrentFrame(pMissile, nFrames);
    }
}
