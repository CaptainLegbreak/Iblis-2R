struct D2Object140F01DE0Strc
{
    char pad0x00[0x140];
    char aMember[8];                    // 0x140
};

struct Transform_140FCA4B0
{
    bool SetAngles();   // 0x0000000140FCA4B0
};

// 0x0000000140F01DE0
bool sub_0000000140F01DE0(D2Object140F01DE0Strc* pObject)
{
    ((Transform_140FCA4B0*)(pObject->aMember))->SetAngles();
    return true;
}
