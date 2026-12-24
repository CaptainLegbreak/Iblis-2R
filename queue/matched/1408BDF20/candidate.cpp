struct D2Object1408BDF20Strc
{
    char pad0x00[0x5C];
    int n5C;                            // 0x5C
    char pad0x60[0x94 - 0x60];
    bool b94;                           // 0x94
};

// 0x00000001408BDF20
bool sub_00000001408BDF20(void* pUnused, D2Object1408BDF20Strc* pObject)
{
    return pObject->b94 && pObject->n5C != 6;
}
