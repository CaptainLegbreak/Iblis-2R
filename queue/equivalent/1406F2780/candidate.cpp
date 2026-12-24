// Sets the float at 0x170 of the entry a handle names, when the handle is still valid and the value is finite
// and not negative.
struct Entry_1406F2780
{
    int nIndex;                             // 0x000
    char unk0x004[0x16C];
    float f170;                             // 0x170
    float f174;                             // 0x174
    char unk0x178[0x20];
    unsigned short nGeneration;             // 0x198
    char unk0x19A[0x26];
};

struct Pool_1406F2780
{
    char unk0x000[0x5F8];
    Entry_1406F2780* pEntries;              // 0x5F8
    char unk0x600[4];
    int nCount;                             // 0x604
};

extern Pool_1406F2780** g_00000001418A7498;   // 0x00000001418A7498

struct Handle_1406F2780
{
    int nIndex;                             // 0x00
    unsigned short nGeneration;             // 0x04
    unsigned short nPool;                   // 0x06
};

__forceinline bool IsFinite_1406F2780(float fValue)
{
    return (*reinterpret_cast<unsigned int*>(&fValue) & 0x7F800000) != 0x7F800000;
}

// 0x00000001406F2780
void sub_00000001406F2780(Handle_1406F2780 tHandle, float fValue)
{
    if (0x800 > tHandle.nPool)
    {
        Pool_1406F2780* pPool = g_00000001418A7498[tHandle.nPool];
        if (pPool && (unsigned int)tHandle.nIndex != 0xFFFFFFFF && tHandle.nIndex >= 0 && tHandle.nIndex < pPool->nCount)
        {
            const int nIndex = tHandle.nIndex;
            if (pPool->pEntries[(long long)nIndex].nIndex == tHandle.nIndex && tHandle.nGeneration == pPool->pEntries[nIndex].nGeneration)
            {
                if (IsFinite_1406F2780(fValue) && !(fValue < 0.0f))
                    pPool->pEntries[nIndex].f170 = fValue;
            }
        }
    }
}
