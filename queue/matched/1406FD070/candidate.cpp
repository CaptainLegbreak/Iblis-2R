struct Joint_1406FD070
{
    char unk0x00[0xAC];
    int nSlot;                      // 0x0AC (the next free slot while unused)
    char unk0xB0[0xD0 - 0xB0];
    unsigned short nGeneration;     // 0x0D0
    char unk0xD2[0xE0 - 0xD2];
};

struct World_1406FD070
{
    char unk0x000[0x4CC];
    volatile int nLocked;           // 0x4CC (read once, as the image loads and tests it)
    char unk0x4D0[0x700 - 0x4D0];
    Joint_1406FD070* pJoints;       // 0x700
    int nJoints;                    // 0x708
    int nCapacity;                  // 0x70C
    char unk0x710[0x714 - 0x710];
    int nFreeSlot;                  // 0x714
};

struct Item;   // a world, as the verified 0x1406F6EC0 unit names the table's type
extern Item** g_00000001418A7498;   // 0x00000001418A7498

void sub_0000000140712700(Joint_1406FD070* pJoint, World_1406FD070* pWorld);   // 0x0000000140712700

inline Joint_1406FD070* GetJoint_1406FD070(World_1406FD070* pWorld, unsigned long long nHandle)
{
    const int nSlot = (int)nHandle;
    if (nSlot >= 0 && nSlot < pWorld->nCapacity)
    {
        Joint_1406FD070* pJoint = &pWorld->pJoints[(int)nHandle];
        if (pJoint->nSlot == nSlot && pJoint->nGeneration == (unsigned short)(nHandle >> 32))
            return pJoint;
    }
    return nullptr;
}

inline void FreeSlot_1406FD070(World_1406FD070* pWorld, Joint_1406FD070* pJoint, unsigned long long nHandle)
{
    if ((unsigned int)nHandle == 0xFFFFFFFFu)
        return;
    const int nSlot = (int)nHandle;
    sub_0000000140712700(pJoint, pWorld);
    Joint_1406FD070* pFree = pWorld->pJoints + nSlot;
    pFree->nSlot = pWorld->nFreeSlot;
    --pWorld->nJoints;
    pWorld->nFreeSlot = nSlot;
}
// The parameter is a small class of its own: that decides which register it is kept in.
struct Handle_1406FD070
{
    unsigned long long nHandle;
    Handle_1406FD070(unsigned long long nHandleIn) : nHandle(nHandleIn) {}
};

// Removes the joint with handle nHandle (world, generation, slot) when the handle is still current and the world is
// not locked: tears it down and puts its slot at the head of the free list.
// 0x00000001406FD070
void sub_00000001406FD070(Handle_1406FD070 tHandle)
{
    const unsigned short nWorld = (unsigned short)(tHandle.nHandle >> 48);
    if (2048 > nWorld)
    {
        if (World_1406FD070* pWorld = reinterpret_cast<World_1406FD070*>(g_00000001418A7498[nWorld]))
        {
            if (!pWorld->nLocked)
            {
                if (Joint_1406FD070* pJoint = GetJoint_1406FD070(pWorld, tHandle.nHandle))
                    FreeSlot_1406FD070(pWorld, pJoint, tHandle.nHandle);
            }
        }
    }
}
