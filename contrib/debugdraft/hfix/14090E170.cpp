// The code of 0x000000014090DF40 with other addresses and constants; the names are placeholders.
struct Object_14090E170;
struct Object_14090E170
{
    char _unk0x00[0xA8];
    void* pB0;                              // 0xA8
};

void _wassert(wchar_t const*, wchar_t const*, unsigned int);   // 0x0000000143A72218

// 0x000000014090E170
void* sub_000000014090E170(void* pArg1)
{
    Object_14090E170* pLocal1 = (Object_14090E170*)pArg1;
    pLocal1 || (_wassert(L"ptRoom", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Dungeon\\Dungeon.cpp", 0x267), 0);
    return pLocal1->pB0;
}
