#include "D2Assert.h"
struct Origin{int x,y;};struct Room_1402AB0A0;
unsigned short sub_00000001402AB0A0(Room_1402AB0A0*,int,int,int); // 0x00000001402AB0A0
extern int g_yOffset; // 0x0000000141EDB204
extern int g_xOffset; // 0x0000000141EDBB80
extern unsigned char*g_map; // 0x0000000141EDBB88
extern const int g_stepY[]; // 0x000000014163D968
extern const int g_stepX[]; // 0x000000014163DB68
inline unsigned char GridValue(Origin*origin,int x,int y){return g_map[((g_yOffset-origin->y+y)<<8)-origin->x+g_xOffset+x];}
// 0x00000001402ECB40
int sub_00000001402ECB40(Origin*origin,Room_1402AB0A0*room,int x,int y,int mask){if(!room)return 0;if(sub_00000001402AB0A0(room,x,y,mask))return 1;D2_ASSERT(origin);do{unsigned direction=GridValue(origin,x,y);y+=g_stepY[direction];x+=g_stepX[direction];if(GridValue(origin,x,y)==8)return 0;}while(!sub_00000001402AB0A0(room,x,y,mask));return 1;}
