struct Unit {
    int type;
};
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0

// 0x140284730
int sub_0000000140284730(void*, void*, void*, Unit* fallback, int, int, int, int, int, Unit* item)
{
    if (!item || item->type != 4)
        item = fallback;
    STATLIST_SetUnitStat(item, 73, 0, 0);
    STATLIST_SetUnitStat(item, 72, 0, 0);
    return 1;
}
