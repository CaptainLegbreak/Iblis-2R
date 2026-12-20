// Full literal permitted primary Common/PATH/PathUtil.cpp98..135.
// Independently source-identified BuildRoad caller supplies four XY inputs, then indexes actual direction-triplet table.
// 0x1402D5270
int sub_00000001402D5270(int x1,int y1,int x2,int y2){int absX=x2-x1;int absY=y2-y1;int dx=absX;int dy=absY;if(absX<0)absX=-absX;if(absY<0)absY=-absY;if(absX>=2*absY){if(dy<0)dy=-1;else dy&=1;}else if(absY>=2*absX){if(dx<0)dx=-1;else dx&=1;}if(dx<-1)dx=-2;else if(dx>1)dx=2;if(dy<-1)dy=-2;else if(dy>1)dy=2;return dy+5*dx+12;}
