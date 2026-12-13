struct sub_0000000140CB2ED0_Rect
{
    sub_0000000140CB2ED0_Rect() : nX(0), nY(0) {}

    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

struct sub_0000000140CB2ED0_Point
{
    int nX;
    int nY;
};

struct sub_0000000140CB2ED0_Object
{
    unsigned char aUnknown00[0x52];
    bool bHidden;
    unsigned char aUnknown53[0x1D];
    sub_0000000140CB2ED0_Rect rect;
    unsigned char aUnknown80[0xF8];
    sub_0000000140CB2ED0_Point position;
};

void sub_0000000140CB2F20(sub_0000000140CB2ED0_Object* pObject);   // 0x0000000140CB2F20

inline sub_0000000140CB2ED0_Rect sub_0000000140CB2ED0_GetRect(const sub_0000000140CB2ED0_Object* pObject)
{
    if (pObject->bHidden)
    {
        return sub_0000000140CB2ED0_Rect();
    }
    return pObject->rect;
}

inline sub_0000000140CB2ED0_Point sub_0000000140CB2ED0_MakePoint(int nX, int nY)
{
    sub_0000000140CB2ED0_Point point;
    point.nX = nX;
    point.nY = nY;
    return point;
}

// 0x0000000140CB2ED0
void sub_0000000140CB2ED0(sub_0000000140CB2ED0_Object* pObject)
{
    const sub_0000000140CB2ED0_Rect rect = sub_0000000140CB2ED0_GetRect(pObject);
    sub_0000000140CB2ED0_Point position;
    position.nX = rect.nX;
    position.nY = rect.nY;
    pObject->position = position;
    sub_0000000140CB2F20(pObject);
}
