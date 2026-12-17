struct Widget;
struct sub_00000001401F2EB0_Object;
struct Point { int x,y; };
Point* sub_0000000140667CC0(Widget*,Point*); // 0x0000000140667CC0
Point* sub_00000001401891A0(Widget*,Point*); // 0x00000001401891A0
int sub_00000001401DAE00(sub_00000001401F2EB0_Object*); // 0x00000001401DAE00
int sub_00000001401DAE80(sub_00000001401F2EB0_Object*); // 0x00000001401DAE80
// 0x00000001401DCAC0
bool sub_00000001401DCAC0(Widget* pWidget,Point point)
{
 Point positionOut,sizeOut;
 Point* pPosition=sub_0000000140667CC0(pWidget,&positionOut);
 int nX=pPosition->x;int nY=pPosition->y;
 Point* pSize=sub_00000001401891A0(pWidget,&sizeOut);
 int nWidth=pSize->x;int nHeight=pSize->y;
 int nMargin=sub_00000001401DAE00((sub_00000001401F2EB0_Object*)pWidget);
 nMargin+=sub_00000001401DAE80((sub_00000001401F2EB0_Object*)pWidget);
 if(point.x<nX || point.y<nY-nMargin || point.x>=nX+nWidth || point.y>=nY+nHeight)return false;
 return true;
}

