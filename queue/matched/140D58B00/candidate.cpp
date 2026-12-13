struct Rect_140D58B00 { float f[8]; };
struct Obj_140D58B00 { char pad[0x28]; Rect_140D58B00 rect; };

// 0x0000000140D58B00
bool sub_0000000140D58B00(Obj_140D58B00* pThis, Rect_140D58B00* pRect)
{
    *pRect = pThis->rect;
    return true;
}
