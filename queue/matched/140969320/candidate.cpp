struct Obj140969320
{
    char pad0[8];
    unsigned int nFlags;
};

// 0x0000000140969320
int sub_0000000140969320(Obj140969320* pThis)
{
    return (pThis->nFlags & 0x200) > 0;
}
