
struct Node_140667610{Node_140667610* pNext;unsigned int nKey;unsigned char nValue;};
extern Node_140667610** g_0000000141ACC1B8; // 0x0000000141ACC1B8
extern unsigned long long g_0000000141ACC1B0; // 0x0000000141ACC1B0
extern int g_0000000141ACC148; // 0x0000000141ACC148
struct Record_140667610{char data[14];};
struct Table_140667610{Record_140667610* pData;char unknown8[32];};
extern Table_140667610 g_0000000141D39DF8[]; // 0x0000000141D39DF8
inline unsigned long long Mix_140667610(unsigned long long h){h^=h>>33;h*=0xFF51AFD7ED558CCDULL;h^=h>>33;h*=0xC4CEB9FE1A85EC53ULL;h^=h>>33;return h;}
inline Node_140667610** FindLink_140667610(unsigned int key){auto link=&g_0000000141ACC1B8[Mix_140667610(key)&(g_0000000141ACC1B0-1)];auto p=*link;while(p&&key!=p->nKey){link=&p->pNext;p=*link;}return link;}
// 0x0000000140667610
Record_140667610* sub_0000000140667610(unsigned int key){unsigned char value=0;if(g_0000000141ACC1B8){auto link=FindLink_140667610(key);if(*link)value=(*link)->nValue;}return &g_0000000141D39DF8[g_0000000141ACC148].pData[value];}
