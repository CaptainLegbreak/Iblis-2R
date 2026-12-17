#include "D2Assert.h"
struct Rect {int left,top,right,bottom;};
struct Bounds {int x,y,width,height;};
struct Unit {char pad[0x38];Bounds* bounds;};
inline Bounds* GetBounds(Unit* u){D2_ASSERT(u);return u->bounds;}
// 0x00000001402AB1B0
int sub_00000001402AB1B0(Unit* u,const Rect* input,Rect* output){if(input->top>input->bottom||input->left>input->right)return 0;auto bounds=GetBounds(u);if(!bounds)return 0;output[0].top=input->top;output[0].bottom=input->bottom;output[0].left=input->left;output[0].right=input->right;int count=1;auto right=bounds->x+bounds->width;if(input->right>=right){output[0].right=right-1;output[1].left=right;output[1].right=input->right;output[1].top=input->top;output[1].bottom=input->bottom;count=2;}auto bottom=bounds->y+bounds->height;if(input->bottom>=bottom){output[0].bottom=bottom-1;output[count].left=input->left;output[count].right=output[0].right;output[count].top=output[0].bottom+1;output[count].bottom=input->bottom;++count;}return count;}
