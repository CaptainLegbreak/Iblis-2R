struct Rect_140D58AE0 { float f[8]; };
struct Obj_140D58AE0 { char pad[0x28]; Rect_140D58AE0 rect; };

// 0x0000000140D58AE0
bool sub_0000000140D58AE0(Obj_140D58AE0* pThis, Rect_140D58AE0 rect)
{
    pThis->rect = rect;
    return true;
}
