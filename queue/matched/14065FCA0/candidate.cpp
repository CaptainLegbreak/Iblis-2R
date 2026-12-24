#include <climits>
#include <cstring>
struct UI{char prefix[0xB9];bool textEnabled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
struct FontStyle;
extern FontStyle g_0000000141999DD0; // 0x0000000141999DD0
extern unsigned g_0000000141999E08; // 0x0000000141999E08
extern unsigned g_0000000141999E0C; // 0x0000000141999E0C
extern unsigned g_0000000141999E10; // 0x0000000141999E10
extern unsigned g_0000000141999E18; // 0x0000000141999E18
struct Point{int x,y;};
struct Font_140664260;
struct Glyph_140664260;
struct Style_140664260;
void sub_0000000140664260(Font_140664260* pFont, Glyph_140664260* pGlyph, int* pSize, float fScale, const Style_140664260* pStyle);   // 0x0000000140664260
unsigned long long sub_0000000140667790(const char*,unsigned long long,int); // 0x0000000140667790
inline bool Enabled(){auto ui=g_0000000141E076A8;if(ui)return ui->textEnabled;return g_0000000141DEF328>0.f;}

// Text width wrapper. Guarded complete directcallee6D3E90 writes exactly Point0/+4; actual minimum8B result, no24B cookie/stack-derived padding. Legacy helper returns64-bit accumulated width.
// 0x000000014065FCA0
int sub_000000014065FCA0(const char* text,FontStyle* style,float scale){if(Enabled()){if(!style){g_0000000141999E10=~0u;g_0000000141999E0C=0;style=&g_0000000141999DD0;g_0000000141999E18=0;g_0000000141999E08=0;}Point limits{INT_MAX,INT_MAX};Point result;sub_0000000140664260((Font_140664260*)text, (Glyph_140664260*)style, (int*)&result, scale, (const Style_140664260*)&limits);return result.x;}return static_cast<int>(sub_0000000140667790(text,std::strlen(text),0));}


