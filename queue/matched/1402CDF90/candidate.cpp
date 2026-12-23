struct Unit {
    int type;
};
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x0000000140254410

// 0x1402CDF90
int sub_00000001402CDF90(void*, void*, void*, Unit* fallback, int, int, int, int, int, Unit* item)
{
    if (!item || item->type != 4)
        item = fallback;
    STATLIST_SetUnitStat(item, 73, 0, 0);
    STATLIST_SetUnitStat(item, 72, 0, 0);
    return 1;
}
