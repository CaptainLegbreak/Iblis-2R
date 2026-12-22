struct Joint_14076CD70
{
    char unk0x00[0xAC];
    int nSlot;                      // 0x0AC (the next free slot while unused)
    char unk0xB0[0xD0 - 0xB0];
    unsigned short nGeneration;     // 0x0D0
    char unk0xD2[0xE0 - 0xD2];
};

struct World_14076CD70
{
    char unk0x000[0x4CC];
    volatile int nLocked;           // 0x4CC (read once, as the image loads and tests it)
    char unk0x4D0[0x700 - 0x4D0];
    Joint_14076CD70* pJoints;       // 0x700
    int nJoints;                    // 0x708
    int nCapacity;                  // 0x70C
    char unk0x710[0x714 - 0x710];
    int nFreeSlot;                  // 0x714
};

struct Item;   // a world, as the verified 0x140766BC0 unit names the table's type
extern Item** g_00000001419966F8;   // 0x00000001419966F8

void sub_0000000140782F40(Joint_14076CD70* pJoint, World_14076CD70* pWorld);   // 0x0000000140782F40

inline Joint_14076CD70* GetJoint_14076CD70(World_14076CD70* pWorld, unsigned long long nHandle)
{
    const int nSlot = (int)nHandle;
    if (nSlot >= 0 && nSlot < pWorld->nCapacity)
    {
        Joint_14076CD70* pJoint = &pWorld->pJoints[(int)nHandle];
        if (pJoint->nSlot == nSlot && pJoint->nGeneration == (unsigned short)(nHandle >> 32))
            return pJoint;
    }
    return nullptr;
}

inline void FreeSlot_14076CD70(World_14076CD70* pWorld, Joint_14076CD70* pJoint, unsigned long long nHandle)
{
    if ((unsigned int)nHandle == 0xFFFFFFFFu)
        return;
    const int nSlot = (int)nHandle;
    sub_0000000140782F40(pJoint, pWorld);
    Joint_14076CD70* pFree = pWorld->pJoints + nSlot;
    pFree->nSlot = pWorld->nFreeSlot;
    --pWorld->nJoints;
    pWorld->nFreeSlot = nSlot;
}
// The parameter is a small class of its own: that decides which register it is kept in.
struct Handle_14076CD70
{
    unsigned long long nHandle;
    Handle_14076CD70(unsigned long long nHandleIn) : nHandle(nHandleIn) {}
};

// Removes the joint with handle nHandle (world, generation, slot) when the handle is still current and the world is
// not locked: tears it down and puts its slot at the head of the free list.
// 0x000000014076CD70
void sub_000000014076CD70(Handle_14076CD70 tHandle)
{
    const unsigned short nWorld = (unsigned short)(tHandle.nHandle >> 48);
    if (2048 > nWorld)
    {
        if (World_14076CD70* pWorld = reinterpret_cast<World_14076CD70*>(g_00000001419966F8[nWorld]))
        {
            if (!pWorld->nLocked)
            {
                if (Joint_14076CD70* pJoint = GetJoint_14076CD70(pWorld, tHandle.nHandle))
                    FreeSlot_14076CD70(pWorld, pJoint, tHandle.nHandle);
            }
        }
    }
}
