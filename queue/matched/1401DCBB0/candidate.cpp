struct sub_00000001401DCBB0_Point
{
    int nX;
    int nY;
};

struct sub_00000001401DCBB0_Size
{
    int nWidth;
    int nHeight;
};

struct sub_00000001401DCBB0_Surface
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown30() = 0;
    virtual void Unknown38() = 0;
    virtual void Unknown40() = 0;
    virtual void Unknown48() = 0;
    virtual void Unknown50() = 0;
    virtual void Unknown58() = 0;
    virtual void Unknown60() = 0;
    virtual void Unknown68() = 0;
    virtual void Unknown70() = 0;
    virtual void Unknown78() = 0;
    virtual void GetSize(sub_00000001401DCBB0_Size* pSize) = 0;
};

// 0x00000001401DCBB0
bool sub_00000001401DCBB0(sub_00000001401DCBB0_Surface* pSurface, sub_00000001401DCBB0_Point point)
{
    sub_00000001401DCBB0_Size size;
    pSurface->GetSize(&size);
    return point.nX >= 0 && point.nX < size.nWidth && point.nY >= 0 && point.nY < size.nHeight;
}
