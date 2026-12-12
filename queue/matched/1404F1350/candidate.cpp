struct D2UnkState1404F1350
{
    char pad00000[0x20038];
    int nState;                     // 0x20038
    char pad2003C[0x403E0 - 0x2003C];
    bool b403E0;                    // 0x403E0
};

// 0x00000001404F1350
bool sub_00000001404F1350(const D2UnkState1404F1350* pThis)
{
    return pThis->nState == 2 ? pThis->b403E0 : false;
}
