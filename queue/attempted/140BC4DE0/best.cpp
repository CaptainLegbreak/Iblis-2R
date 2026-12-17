#include <string.h>
struct Source_BC4DE0{const char* text;};
inline bool Space_BC4DE0(char c){return c==' '||(unsigned char)(c-9)<=4;}
inline unsigned Digit_BC4DE0(char c){if((unsigned char)(c-'0')<=9)return c-'0';if((unsigned char)(c-'a')<=25)return c-'a'+10;if((unsigned char)(c-'A')<=25)return c-'A'+10;return ~0u;}
// Parses the observed signed decimal representation, preserving native32-bit wrap tracking and bounds.
// 0x0000000140BC4DE0
int sub_0000000140BC4DE0(Source_BC4DE0* source){const char* p=source->text;char sign=*p++;while(Space_BC4DE0(sign))sign=*p++;char c=sign;if(c=='+'||c=='-')c=*p++;bool overflow=false;unsigned int value=0;for(;;){unsigned int digit=Digit_BC4DE0(c);if(digit>=10)break;unsigned int previous=value;value=value*10+digit;if((int)value<(int)previous)overflow=true;c=*p++;}if(overflow){unsigned int previous=value;value=sign=='-'?0x80000000u:0x7fffffffu;if(previous==value)memset(&overflow,0,sizeof overflow);}if(sign=='-'&&!overflow)value=0u-value;return(int)value;}

