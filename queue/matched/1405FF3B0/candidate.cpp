struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Update_1406015F0;

// A path key and its text, built from a stored source.
struct Key_140601280
{
    int aPath[2];                           // 0x00
    int nCount;                             // 0x08
    int nPad;                               // 0x0C
    char* pData;                            // 0x10
    unsigned long long nSize;               // 0x18
    unsigned long long nCapacity;           // 0x20: top bit set = storage not owned
    char aInline[0x18];                     // 0x28

    ~Key_140601280()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Source_1405FF3B0
{
    int nId;                                // 0x00
    unsigned char nKind;                    // 0x04
    char pad5[3];
    char tText[0x28];                       // 0x08
};
Key_140601280* Request_140600F10(Key_140601280* pKey, int nId, unsigned char nKind, void* pText);   // 0x0000000140600F10

struct Owner_1406015F0
{
    char pad0[0x4F8];
    Source_1405FF3B0 aSources[8];           // 0x4F8
    int nSources;                           // 0x678
    char unk0x67C[0x1800 - 0x67C];
    unsigned long long nInterval;           // 0x1800
    float fInterval;                        // 0x1808

    void sub_00000001406015F0(const Update_1406015F0* pUpdate);   // 0x00000001406015F0
    void sub_00000001405FF3B0();
};

// Re-applies every stored source as an update.
// 0x00000001405FF3B0
void Owner_1406015F0::sub_00000001405FF3B0()
{
    for (int i = 0; i < nSources; ++i) {
        Key_140601280 tKey;
        Request_140600F10(&tKey, aSources[i].nId, aSources[i].nKind, aSources[i].tText);
        sub_00000001406015F0(reinterpret_cast<const Update_1406015F0*>(&tKey));
    }
    nInterval = (unsigned long long)(fInterval * 1000000000.0);
}
