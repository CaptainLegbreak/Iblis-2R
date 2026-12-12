struct D2Object1401CD6C0Strc
{
    char pad0x00[0x128];
    unsigned int dwFlags;               // 0x128
};

// Sets flag 0x40000 on its object.
// 0x00000001401CD6C0
void sub_00000001401CD6C0(D2Object1401CD6C0Strc* pObject)
{
    if (pObject)
    {
        pObject->dwFlags |= 0x40000;
    }
}
