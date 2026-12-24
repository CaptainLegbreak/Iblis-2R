#include "D2Assert.h"

struct Unit_1400EE480;
struct Item_14011C0A0;
struct sub_0000000140087B30_State;

struct MissileData_1400FBA70
{
    char unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    char unk0x12[0x02];
    float fCurrentFrame;                    // 0x14
};

struct Motion_1400FBA70
{
    int unk0x00;
    int nFirst[3];                          // 0x04
    int nSecond[3];                         // 0x10
};

struct GfxData_1400FBA70
{
    char unk0x00[0x448];
    Motion_1400FBA70* pMotion;              // 0x448
};

struct Object140107760
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    MissileData_1400FBA70* data;            // 0x10
    char gap18[0x60];
    GfxData_1400FBA70* gfx;                // 0x78
    char gap80[0x28];
    sub_0000000140087B30_State* pAttachment;      // 0xA8
    char gapB0[0x74];
    unsigned nFlags124;                         // 0x124
    char gap128[0x95];
    unsigned char version;                  // 0x1BD
};

struct Record_1400C5F30
{
    char gap[0x32];
    short sound;                            // 0x32
    char gap34[0x48];
    int p0;                                 // 0x7C
    int p1;                                 // 0x80
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
void sub_0000000140087B30(sub_0000000140087B30_State* pState);   // 0x0000000140087B30
void CUNIT_RemoveServerSideUnit(int, int);   // 0x0000000140067750
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(int nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

inline Record_1400C5F30* MISSILE_GetMissilesTxtRecordFromUnit(Object140107760* pUnit)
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
    return sub_00000001400C5F30(nVersion, nClassId);
}

inline sub_0000000140087B30_State* ResetLight(Object140107760* u)
{
    sub_0000000140087B30_State* p = u->pAttachment;
    u->pAttachment = nullptr;
    return p;
}

// MISSILE_CltDoDefault (Iblis-Codex): stops the missile's sound, frees its light and removes it.
__forceinline void MISSILE_CltDoDefault(Object140107760* u)
{
    if (!u)
        return;
    Record_1400C5F30* row = sub_00000001400C5F30(u->version, u->classId);
    if (row && row->sound >= 0)
    {
        void* sound = sub_000000014011C0A0(reinterpret_cast<Unit_1400EE480*>(u), row->sound);
        if (sound)
            sub_00000001400EE480(sound, reinterpret_cast<Unit_1400EE480*>(u), 0);
    }
    sub_0000000140087B30_State* light = ResetLight(u);
    if (light)
        sub_0000000140087B30(light);
    if (u->nFlags124 & 0x200000)
        CUNIT_RemoveServerSideUnit(u->id, u->type);
    else
        CLIENT_RemoveUnit(u->id, u->type);
}

inline Motion_1400FBA70* GetMotion(Object140107760* pUnit)
{
    if (!pUnit || !pUnit->gfx)
        return nullptr;
    return pUnit->gfx->pMotion;
}

inline void GFXUTIL_SetMotionVectorA(Object140107760* pUnit, int nX, int nY, int nZ)
{
    if (Motion_1400FBA70* pMotion = GetMotion(pUnit))
    {
        pMotion->nFirst[0] = nX << 11;
        pMotion->nFirst[1] = nY << 11;
        pMotion->nFirst[2] = nZ << 11;
    }
}

inline void GFXUTIL_SetMotionVectorB(Object140107760* pUnit, int nX, int nY, int nZ)
{
    if (Motion_1400FBA70* pMotion = GetMotion(pUnit))
    {
        pMotion->nSecond[0] = nX << 11;
        pMotion->nSecond[1] = nY << 11;
        pMotion->nSecond[2] = nZ << 11;
    }
}

inline int UNITS_GetType(Object140107760* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->type;
}

inline void MISSILE_SetTotalFrames(Object140107760* pUnit, int nFrames)
{
    if (!pUnit || UNITS_GetType(pUnit) != 3)
        return;
    if (MissileData_1400FBA70* pData = pUnit->data)
    {
        const int nMin = -32768;
        int nLimit = 32767;
        const int& nMax = nLimit;
        const int nClamped = nFrames > nMin ? nFrames : nMin;
        const int nResult = nClamped < nMax ? nClamped : nMax;
        pData->nTotalFrames = (short)nResult;
    }
}

inline void MISSILE_SetCurrentFrame(Object140107760* pUnit, int nFrames)
{
    if (!pUnit || UNITS_GetType(pUnit) != 3)
        return;
    if (MissileData_1400FBA70* pData = pUnit->data)
        pData->fCurrentFrame = (float)(nFrames * 40);
}

// MISSILE_InitMotion (Iblis-Codex): sets a client missile's two motion vectors and its frame count from its record.
// 0x00000001400FBA70
void sub_00000001400FBA70(Object140107760* pMissile)
{
    Record_1400C5F30* pRecord = MISSILE_GetMissilesTxtRecordFromUnit(pMissile);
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
