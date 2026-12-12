struct Obj1409DBF30
{
    char pad0[8];
    unsigned int nFlags;
};

// 0x00000001409DBF30
int sub_00000001409DBF30(Obj1409DBF30* pThis)
{
    return (pThis->nFlags & 0x200) > 0;
}
