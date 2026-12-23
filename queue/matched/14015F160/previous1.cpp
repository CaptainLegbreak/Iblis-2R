#include <algorithm>
int sub_00000001400658B0(); // 0x00000001400658B0
int sub_0000000140065940(); // 0x0000000140065940
void sub_0000000140160F80(); // 0x0000000140160F80
extern int g_0000000141EDADD0; // 0x0000000141EDADD0
// iblis: differs native reads/writes signed DWORD X and separately addresses adjacent DWORD Y at+4; legacy void* combines two32-bit coordinates.
extern int g_0000000141EDADD4; // 0x0000000141EDADD4
extern bool g_0000000141EDADCC; // 0x0000000141EDADCC
extern int gbWritingCrashReport; // 0x0000000141EF818C
// non-original: inferred cursor position update and signed screen clipping.
// 0x000000014015F160
void sub_000000014015F160(int x,int y){
 int oldX=g_0000000141EDADD0,oldY=g_0000000141EDADD4;
 g_0000000141EDADD0=x;g_0000000141EDADD4=y;
 if(x!=oldX||y!=oldY){sub_0000000140160F80();g_0000000141EDADCC=1;}
 if(!gbWritingCrashReport){
  int maxX=sub_00000001400658B0()-1;int clippedX=g_0000000141EDADD0;if(clippedX<0)clippedX=0;else if(maxX<clippedX)clippedX=maxX;
  int maxY=sub_0000000140065940()-1;int clippedY=g_0000000141EDADD4<0?0:std::min(g_0000000141EDADD4,maxY);
  if(clippedX!=g_0000000141EDADD0||clippedY!=g_0000000141EDADD4){g_0000000141EDADD0=clippedX;g_0000000141EDADD4=clippedY;}
 }
}


