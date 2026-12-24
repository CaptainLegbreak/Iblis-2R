struct Unit;
void* GetPlayerData(Unit*); // 0x140236970
int sub_0000000140241450(void*, int); // 0x140241450

// 0x140436280
int sub_0000000140436280(void*, Unit* unit)
{
    void* inventory = GetPlayerData(unit);
    if (inventory && sub_0000000140241450(inventory, 0))
        return 1;
    return 0;
}
