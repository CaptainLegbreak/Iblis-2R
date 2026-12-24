struct Resource_00000001409D5260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Target_00000001409D5260
{
    char pad0[0x98];
    Resource_00000001409D5260* pFirst;     // 0x98
    char padA0[0x20];
    Resource_00000001409D5260* pSecond;    // 0xC0
    char padC8[0x28];
    Resource_00000001409D5260* pThird;     // 0xF0
    char padF8[0x10];
    Resource_00000001409D5260* pFourth;    // 0x108
};

struct Owner_00000001409D5260
{
    void ReleaseResources(Target_00000001409D5260* pTarget);
};

// Releases the four resources a target holds and clears each pointer.
// 0x00000001409D5260
void Owner_00000001409D5260::ReleaseResources(Target_00000001409D5260* pTarget)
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
