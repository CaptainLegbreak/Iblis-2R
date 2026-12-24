
## 2r-lanes0406-esk (esk), 2026-12-16 22:36:40

Bounded path normalization431 B source has395 byte differences dominated by register allocation and leaf shrink-save layout. Initial if dispatch422 B; switch dot handling426; signed range distance431. Native scanR14, segmentR10, delimiterR11, outputbaseR9, depthESI, parentsEBP, limitRBX; ours scanR9, segmentRBX, delimiterR8, baseR11, depthEBP, parentsR14, limitRSI. Separate force-inline normalization stage inert422. Final goto-next version same431. Actual93847 exact pairing has no source file in refs. No pointless register permutations.

Original-image compatibility provenance: mandatory guarded runner, original image SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered105-page ranges excluded. No game execution or direct compiler.

```cpp
inline bool Slash_140B4C850(unsigned char c){return c=='/'||c=='\\';}
// Bounded path normalization with preserved leading root separators.
// 0x0000000140B4C850
void sub_0000000140B4C850(char* output,unsigned long long capacity,const char* input){auto limit=output+capacity-1;auto out=output;auto segment=input;auto scan=input;unsigned depth=0,parents=0;char delimiter;do{const char* end;do{end=scan;delimiter=*scan++;}while(!Slash_140B4C850(delimiter)&&delimiter);long long length=end-segment;bool parent=false;switch(length){case 1:if(*segment!='.')goto copy;length=0;break;case 2:if(segment[0]!='.'||segment[1]!='.')goto copy;if(depth){length=0;while(out>output){--out;if(*out=='/')break;}--depth;}parent=true;break;}if(!length&&out!=output&&!(out==output+1&&*output=='/')&&delimiter){}else copy: if(segment==input&&end==input&&delimiter){if(out<limit)*out++='/';}else if(segment==input+1&&end==input+1&&out==output+1&&*output=='/'&&delimiter){if(out<limit)*out++='/';}else{if((depth||parents)&&out<limit)*out++='/';for(unsigned long long i=0;i<length;++i){if(out<limit)*out++=segment[i];}if(length){if(parent)++parents;else++depth;}}segment=scan;}while(delimiter);*out=0;unsigned char first=*output;if(first&&output[1]==':'&&output[2]=='/')*output=(unsigned char)(first-'A')<=25?first+32:first;}

```
