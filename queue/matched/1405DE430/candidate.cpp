extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* SRWLock);

struct Vec3
{
    float x;
    float y;
    float z;
};

struct SrvObj1405DE430
{
    void* pLock;             // 0x00
    char aPad08[0x28];       // 0x08
    Vec3 vPos;               // 0x30
    char aPad3C[0x29];       // 0x3C
    bool bDirty;             // 0x65
};

struct SrvHolder1405DE430
{
    SrvObj1405DE430* pObj;   // 0x00
};

// 0x00000001405DE430
void sub_00000001405DE430(SrvHolder1405DE430* pHolder, float fX, float fY, float fZ)
{
    SrvObj1405DE430* pObj = pHolder->pObj;
    if (pObj)
    {
        AcquireSRWLockExclusive(&pObj->pLock);
        pObj->bDirty = pObj->bDirty || pObj->vPos.x != fX || pObj->vPos.y != fY || pObj->vPos.z != fZ;
        pObj->vPos = { fX, fY, fZ };
        ReleaseSRWLockExclusive(&pObj->pLock);
    }
}
