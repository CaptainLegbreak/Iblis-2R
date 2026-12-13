// The FriendsListItemWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406C2FF0
{
    EnumType_00000001406C2FF0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406C2FF0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173F878[];   // 0x000000014173F878
extern const char g_0000000141F6F248[];   // 0x0000000141F6F248
extern const char g_0000000141746308[];   // 0x0000000141746308

struct FriendsListItemWidget_00000001406C2FF0 : EnumType_00000001406C2FF0
{
    FriendsListItemWidget_00000001406C2FF0() : EnumType_00000001406C2FF0("FriendsListItemWidget", sub_0000000140665A70(g_000000014173F878), g_0000000141F6F248)
    {
        pVtbl = g_0000000141746308;
    }
    ~FriendsListItemWidget_00000001406C2FF0()
    {
        pVtbl = g_0000000141746308;
    }
};

// 0x00000001406C2FF0
EnumType_00000001406C2FF0* sub_00000001406C2FF0()
{
    static FriendsListItemWidget_00000001406C2FF0 s_tType;
    return &s_tType;
}
