struct sub_00000001401F2EB0_Object;
struct Point { int x,y;Point() {} };
struct Widget {
 Point GetPosition(); // 0x0000000140667CC0
 Point GetSize(); // 0x00000001401891A0
};
int sub_00000001401DAE00(sub_00000001401F2EB0_Object*); // 0x00000001401DAE00
int sub_00000001401DAE80(sub_00000001401F2EB0_Object*); // 0x00000001401DAE80
// 0x00000001401DCAC0
bool sub_00000001401DCAC0(Widget* pWidget,Point point)
{
 Point pos=pWidget->GetPosition();
 int nX=pos.x,nY=pos.y;
 Point size=pWidget->GetSize();
 int nWidth=size.x,nHeight=size.y;
 int nMargin=sub_00000001401DAE00((sub_00000001401F2EB0_Object*)pWidget);
 nMargin+=sub_00000001401DAE80((sub_00000001401F2EB0_Object*)pWidget);
 if(point.x<nX || point.y<nY-nMargin || point.x>=nX+nWidth || point.y>=nY+nHeight)return false;
 return true;
}

