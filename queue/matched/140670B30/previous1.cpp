struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Update_140670EA0;

// A path key and its text, built from a stored source.
struct Key_140670B30
{
    int aPath[2];                           // 0x00
    int nCount;                             // 0x08
    int nPad;                               // 0x0C
    char* pData;                            // 0x10
    unsigned long long nSize;               // 0x18
    unsigned long long nCapacity;           // 0x20: top bit set = storage not owned
    char aInline[0x18];                     // 0x28

    ~Key_140670B30()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Source_140670B30
{
    int nId;                                // 0x00
    unsigned char nKind;                    // 0x04
    char pad5[3];
    char tText[0x28];                       // 0x08
};
Key_140670B30* sub_00000001406707C0(Key_140670B30* pKey, int nId, unsigned char nKind, void* pText);   // 0x00000001406707C0

struct Owner_140670EA0
{
    char pad0[0x4F8];
    Source_140670B30 aSources[8];           // 0x4F8
    int nSources;                           // 0x678

    void sub_0000000140670EA0(const Update_140670EA0* pUpdate);   // 0x0000000140670EA0
    void sub_0000000140670B30();
};

// Re-applies every stored source as an update.
// 0x0000000140670B30
void Owner_140670EA0::sub_0000000140670B30()
{
    for (int i = 0; i < nSources; ++i) {
        Key_140670B30 tKey;
        sub_00000001406707C0(&tKey, aSources[i].nId, aSources[i].nKind, aSources[i].tText);
        sub_0000000140670EA0(reinterpret_cast<const Update_140670EA0*>(&tKey));
    }
}
