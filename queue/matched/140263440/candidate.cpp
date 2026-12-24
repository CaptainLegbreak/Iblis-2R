#include "D2Assert.h"
// Full primary COLLISION_AdaptBoundingBoxToGrid Collisn546. Fresh-owner restores literal output[0] publication/reloads, rather than old input/bound-coordinate substitutes.
struct Grid{int x,y,width,height;};struct Room{char gap[0x38];Grid*grid;};struct Box{int left,bottom,right,top;};
inline Grid*GetGrid(Room*room){D2_ASSERT(room);return room->grid;}
// 0x0000000140263440
int sub_0000000140263440(Room*room,Box*input,Box*output){
 if(input->bottom>input->top||input->left>input->right)return 0;
 Grid*grid=GetGrid(room);if(!grid)return 0;
 int count=1;output[0].bottom=input->bottom;output[0].top=input->top;output[0].left=input->left;output[0].right=input->right;
 if(input->right>=grid->x+grid->width){output[0].right=grid->x+grid->width-1;output[count].left=output[0].right+1;output[count].right=input->right;output[count].bottom=output[0].bottom;output[count].top=output[0].top;++count;}
 if(input->top>=grid->y+grid->height){output[0].top=grid->y+grid->height-1;output[count].left=output[0].left;output[count].right=output[0].right;output[count].bottom=output[0].top+1;output[count].top=input->top;++count;}
 return count;
}
