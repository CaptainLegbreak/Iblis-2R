struct Vec16_1401DF400 { int nX; int nY; long long unk0x08; };
struct Point_1401DF400 { int nX; int nY; };
struct Object_1401DF400 { char unk0x00[0x52]; bool bFlag; char unk0x53[0x1D]; Vec16_1401DF400 v70; char unk0x80[0x10C]; Point_1401DF400 pt18C; };
// 0x00000001401DF400
void sub_00000001401DF400(Object_1401DF400* pObject)
{
    Vec16_1401DF400 v;
    if (pObject->bFlag) { v.nX = 0; v.nY = 0; }
    else v = pObject->v70;
    Point_1401DF400 pt;
    pt.nX = v.nX;
    pt.nY = v.nY;
    pObject->pt18C = pt;
}
