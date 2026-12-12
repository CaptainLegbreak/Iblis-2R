struct Unit;
void* GetPlayerData(Unit*); // 0x14027D6D0
int sub_0000000140288380(void*, int); // 0x140288380

// 0x140481920
int sub_0000000140481920(void*, Unit* unit)
{
    void* inventory = GetPlayerData(unit);
    if (inventory && sub_0000000140288380(inventory, 0))
        return 1;
    return 0;
}
