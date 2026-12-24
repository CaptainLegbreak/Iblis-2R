struct Rect_140CD48A0 { float f[8]; };
struct Obj_140CD48A0 { char pad[0x28]; Rect_140CD48A0 rect; };

// 0x0000000140CD48A0
bool sub_0000000140CD48A0(Obj_140CD48A0* pThis, Rect_140CD48A0* pRect)
{
    *pRect = pThis->rect;
    return true;
}
