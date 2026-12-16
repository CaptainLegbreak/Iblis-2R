extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* SRWLock);

struct Vec3
{
    float x;
    float y;
    float z;
};

struct SrvObj14064DD50
{
    void* pLock;             // 0x00
    char aPad08[0x28];       // 0x08
    Vec3 vPos;               // 0x30
    char aPad3C[0x29];       // 0x3C
    bool bDirty;             // 0x65
};

struct SrvHolder14064DD50
{
    SrvObj14064DD50* pObj;   // 0x00
};

// 0x000000014064DD50
void sub_000000014064DD50(SrvHolder14064DD50* pHolder, float fX, float fY, float fZ)
{
    SrvObj14064DD50* pObj = pHolder->pObj;
    if (pObj)
    {
        AcquireSRWLockExclusive(&pObj->pLock);
        pObj->bDirty = pObj->bDirty || pObj->vPos.x != fX || pObj->vPos.y != fY || pObj->vPos.z != fZ;
        pObj->vPos = { fX, fY, fZ };
        ReleaseSRWLockExclusive(&pObj->pLock);
    }
}
