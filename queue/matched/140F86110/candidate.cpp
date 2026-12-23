struct D2Object140F86110Strc
{
    char pad0x00[0x140];
    char aMember[8];                    // 0x140
};

struct Transform_14104E780
{
    bool SetAngles();   // 0x000000014104E780
};

// 0x0000000140F86110
bool sub_0000000140F86110(D2Object140F86110Strc* pObject)
{
    ((Transform_14104E780*)(pObject->aMember))->SetAngles();
    return true;
}
