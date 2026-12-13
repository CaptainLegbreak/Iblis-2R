extern void* g_0000000142621E20;   // 0x0000000142621E20

struct Member_000000014104EE30
{
    void* p;
    void Reset(int nMode);   // 0x000000014061D0E0
};

struct Record_000000014104EE30
{
    char aPad00[0x08];
    Member_000000014104EE30 tMember;   // 0x08
    void* pNext;                 // 0x10
    char aPad18[0x47 - 0x18];
    unsigned char bFlag;         // 0x47
    void* pDefault;              // 0x48
    int nCount;                  // 0x50
    char aPad54[0x58 - 0x54];
    unsigned char bState;        // 0x58
    char aPad59[0x60 - 0x59];
    void* aSlots[4];             // 0x60
    void Clear();
};

// 0x000000014104EE30
void Record_000000014104EE30::Clear()
{
    tMember.Reset(0);
    pNext = nullptr;
    pDefault = g_0000000142621E20;
    bFlag = 0;
    nCount = 0;
    bState = 0;
    for (int i = 0; i < 4; ++i)
        aSlots[i] = nullptr;
}
