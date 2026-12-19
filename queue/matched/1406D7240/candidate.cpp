
struct Node_1406D7240{Node_1406D7240* pNext;unsigned int nKey;unsigned char nValue;};
extern Node_1406D7240** g_0000000141BBB3D0; // 0x0000000141BBB3D0
extern unsigned long long g_0000000141BBB3C8; // 0x0000000141BBB3C8
extern int g_00000001419F66FC; // 0x00000001419F66FC
struct Record_1406D7240{char data[14];};
struct Table_1406D7240{Record_1406D7240* pData;char unknown8[32];};
extern Table_1406D7240 g_0000000141E29078[]; // 0x0000000141E29078
inline unsigned long long Mix_1406D7240(unsigned long long h){h^=h>>33;h*=0xFF51AFD7ED558CCDULL;h^=h>>33;h*=0xC4CEB9FE1A85EC53ULL;h^=h>>33;return h;}
inline Node_1406D7240** FindLink_1406D7240(unsigned int key){auto link=&g_0000000141BBB3D0[Mix_1406D7240(key)&(g_0000000141BBB3C8-1)];auto p=*link;while(p&&key!=p->nKey){link=&p->pNext;p=*link;}return link;}
// 0x00000001406D7240
Record_1406D7240* sub_00000001406D7240(unsigned int key){unsigned char value=0;if(g_0000000141BBB3D0){auto link=FindLink_1406D7240(key);if(*link)value=(*link)->nValue;}return &g_0000000141E29078[g_00000001419F66FC].pData[value];}
