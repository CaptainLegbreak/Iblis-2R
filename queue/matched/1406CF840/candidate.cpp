#include <climits>
#include <cstring>
struct UI{char prefix[0xB9];bool textEnabled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
struct FontStyle;
extern FontStyle g_0000000141A88FD0; // 0x0000000141A88FD0
extern unsigned g_0000000141A89008; // 0x0000000141A89008
extern unsigned g_0000000141A8900C; // 0x0000000141A8900C
extern unsigned g_0000000141A89010; // 0x0000000141A89010
extern unsigned g_0000000141A89018; // 0x0000000141A89018
struct Point{int x,y;};
void sub_00000001406D3E90(const char*,FontStyle*,Point*,float,const Point*); // 0x00000001406D3E90
unsigned long long sub_00000001406D73C0(const char*,unsigned long long,int); // 0x00000001406D73C0
inline bool Enabled(){auto ui=g_0000000141EF6910;if(ui)return ui->textEnabled;return g_0000000141EDE590>0.f;}

// Text width wrapper. Guarded complete directcallee6D3E90 writes exactly Point0/+4; actual minimum8B result, no24B cookie/stack-derived padding. Legacy helper returns64-bit accumulated width.
// 0x00000001406CF840
int sub_00000001406CF840(const char* text,FontStyle* style,float scale){if(Enabled()){if(!style){g_0000000141A89010=~0u;g_0000000141A8900C=0;style=&g_0000000141A88FD0;g_0000000141A89018=0;g_0000000141A89008=0;}Point limits{INT_MAX,INT_MAX};Point result;sub_00000001406D3E90(text,style,&result,scale,&limits);return result.x;}return static_cast<int>(sub_00000001406D73C0(text,std::strlen(text),0));}


