#include <algorithm>
int sub_00000001400609B0(); // 0x00000001400609B0
int sub_0000000140060A40(); // 0x0000000140060A40
void sub_0000000140134D90(); // 0x0000000140134D90
extern int g_0000000141DEBB30; // 0x0000000141DEBB30
extern int g_0000000141DEBB34; // 0x0000000141DEBB34
extern bool g_0000000141DEBB2C; // 0x0000000141DEBB2C
extern int gbWritingCrashReport; // 0x0000000141E08F1C
// non-original: inferred cursor position update and signed screen clipping.
// 0x0000000140133C20
void sub_0000000140133C20(int x,int y){
 int oldX=g_0000000141DEBB30,oldY=g_0000000141DEBB34;
 g_0000000141DEBB30=x;g_0000000141DEBB34=y;
 if(x!=oldX||y!=oldY){sub_0000000140134D90();g_0000000141DEBB2C=1;}
 if(!gbWritingCrashReport){
  int maxX=sub_00000001400609B0()-1;int clippedX=g_0000000141DEBB30;if(clippedX<0)clippedX=0;else if(maxX<clippedX)clippedX=maxX;
  int maxY=sub_0000000140060A40()-1;int clippedY=g_0000000141DEBB34<0?0:std::min(g_0000000141DEBB34,maxY);
  if(clippedX!=g_0000000141DEBB30||clippedY!=g_0000000141DEBB34){g_0000000141DEBB30=clippedX;g_0000000141DEBB34=clippedY;}
 }
}


