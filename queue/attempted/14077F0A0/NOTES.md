
## 2r-lanes0406-esk (esk), 2026-12-16 22:36:22

In-place path normalization367 B: baseline372, explicit labels359, nested skip351, split slash/dot374. Native reload and skip-loop block placement differ, plus original first-byte EAX and table R11. Signed char and int first-cache inert. All dot/parent/root behavior retained. Need actual path helper body or different structured scanner mechanism; no speculative game middleware identity.

Original-image compatibility provenance: mandatory guarded runner, original image SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered105-page ranges excluded. No game execution or direct compiler.

```cpp
extern unsigned short g_0000000141CF8320[]; // 0x0000000141CF8320
inline bool Slash_14077F0A0(unsigned char c){return c=='/'||c=='\\';}
// Canonicalizes separators and removes dot segments in place.
// 0x000000014077F0A0
void sub_000000014077F0A0(char* path){if(!path||!*path)return;auto p=path;unsigned char c=*p;if((g_0000000141CF8320[c]&12)&&p[1]==':'&&(Slash_14077F0A0(p[2])||!p[2])){*p=((unsigned char*)g_0000000141CF8320)[512+c];p+=2;c=*p;}auto out=p;if(Slash_14077F0A0(c)){do{++p;}while(Slash_14077F0A0(*p));*out++='/';}auto base=out;unsigned depth=0;while(*p){c=*p;if(Slash_14077F0A0(c)||(c=='.'&&(Slash_14077F0A0(p[1])||!p[1]))){++p;continue;}if(c=='.'&&p[1]=='.'&&(Slash_14077F0A0(p[2])||!p[2])){p+=2;if(!depth){*out++='.';*out++='.';if(*p)*out++='/';}else{--depth;do{--out;}while(out>base&&out[-1]!='/');}}else{if(!c)break;++depth;do{++p;*out++=c;c=*p;}while(c&&!Slash_14077F0A0(c));if(c)*out++='/';}}if(out>base&&out[-1]=='/')--out;*out=0;}

```
