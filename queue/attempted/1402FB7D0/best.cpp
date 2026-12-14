inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};

void sub_00000001407D0100();   // 0x00000001407D0100
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

struct Lists_1402FB7D0
{
    char _unk0x00[0x28];
    void* p28 = 0;                    // 0x28
    void* p30 = 0;                    // 0x30
    char _unk0x38[0x08];
    void* p40 = 0;                    // 0x40
    void* p48 = 0;                    // 0x48
    void* p50 = 0;                    // 0x50
    char _unk0x58[0x08];
    void* p60 = 0;                    // 0x60
    void* p68 = 0;                    // 0x68
    void* p70 = 0;                    // 0x70
    char _unk0x78[0x08];
};

struct Owner_1402FB7D0
{
    char _unk0x00[0x88];
    Lists_1402FB7D0* pLists;        // 0x88
};

// Creates the owner's zeroed 0x80-byte list block the first time it is needed.
// 0x00000001402FB7D0
void sub_00000001402FB7D0(Owner_1402FB7D0* pOwner)
{
    if (!pOwner->pLists)
    {
        sub_00000001407D0100();
        Lists_1402FB7D0* pLists = (Lists_1402FB7D0*)((D2AllocatorStrc*)g_0000000141D0B100)->Alloc(sizeof(Lists_1402FB7D0), 16);
        *pLists = {};
        pOwner->pLists = pLists;
    }
}
