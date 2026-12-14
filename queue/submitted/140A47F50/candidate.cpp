struct Resource_0000000140A47F50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Target_0000000140A47F50
{
    char pad0[0x98];
    Resource_0000000140A47F50* pFirst;     // 0x98
    char padA0[0x20];
    Resource_0000000140A47F50* pSecond;    // 0xC0
    char padC8[0x28];
    Resource_0000000140A47F50* pThird;     // 0xF0
    char padF8[0x10];
    Resource_0000000140A47F50* pFourth;    // 0x108
};

struct Owner_0000000140A47F50
{
    void ReleaseResources(Target_0000000140A47F50* pTarget);
};

// Releases the four resources a target holds and clears each pointer.
// 0x0000000140A47F50
void Owner_0000000140A47F50::ReleaseResources(Target_0000000140A47F50* pTarget)
{
    if (pTarget->pFirst)
    {
        pTarget->pFirst->Release();
        pTarget->pFirst = nullptr;
    }
    if (pTarget->pSecond)
    {
        pTarget->pSecond->Release();
        pTarget->pSecond = nullptr;
    }
    if (pTarget->pThird)
    {
        pTarget->pThird->Release();
        pTarget->pThird = nullptr;
    }
    if (pTarget->pFourth)
    {
        pTarget->pFourth->Release();
        pTarget->pFourth = nullptr;
    }
}
