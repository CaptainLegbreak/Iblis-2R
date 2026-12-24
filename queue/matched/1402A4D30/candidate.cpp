#include "D2Assert.h"
struct Origin{int x,y;};struct Room_140263330;
unsigned short sub_0000000140263330(Room_140263330*,int,int,int); // 0x0000000140263330
extern int g_yOffset; // 0x0000000141DEBF9C
extern int g_xOffset; // 0x0000000141DEC918
extern unsigned char*g_map; // 0x0000000141DEC920
extern const int g_stepY[]; // 0x000000014156FCD8
extern const int g_stepX[]; // 0x000000014156FE48
inline unsigned char GridValue(Origin*origin,int x,int y){return g_map[((g_yOffset-origin->y+y)<<8)-origin->x+g_xOffset+x];}
// 0x00000001402A4D30
int sub_00000001402A4D30(Origin*origin,Room_140263330*room,int x,int y,int mask){if(!room)return 0;if(sub_0000000140263330(room,x,y,mask))return 1;D2_ASSERT(origin);do{unsigned direction=GridValue(origin,x,y);y+=g_stepY[direction];x+=g_stepX[direction];if(GridValue(origin,x,y)==8)return 0;}while(!sub_0000000140263330(room,x,y,mask));return 1;}
