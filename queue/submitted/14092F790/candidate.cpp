struct D2Object14092F790Strc
{
    char pad0x00[0x5C];
    int n5C;                            // 0x5C
    char pad0x60[0x94 - 0x60];
    bool b94;                           // 0x94
};

// 0x000000014092F790
bool sub_000000014092F790(void* pUnused, D2Object14092F790Strc* pObject)
{
    return pObject->b94 && pObject->n5C != 6;
}
