struct Vec16_14019CB10 { int nX; int nY; long long unk0x08; };
struct Point_14019CB10 { int nX; int nY; };
struct Object_14019CB10 { char unk0x00[0x52]; bool bFlag; char unk0x53[0x1D]; Vec16_14019CB10 v70; char unk0x80[0x10C]; Point_14019CB10 pt18C; };
// 0x000000014019CB10
void sub_000000014019CB10(Object_14019CB10* pObject)
{
    Vec16_14019CB10 v;
    if (pObject->bFlag) { v.nX = 0; v.nY = 0; }
    else v = pObject->v70;
    Point_14019CB10 pt;
    pt.nX = v.nX;
    pt.nY = v.nY;
    pObject->pt18C = pt;
}
