// Non-original inferred abstract string source; it is passed indirectly and is not modified by this parsing body.
struct Source_BC4F70{const char*text;};
inline unsigned int Digit_BC4F70(char c){if((unsigned char)(c-'0')<=9)return c-'0';if((unsigned char)(c-'a')<=25)return c-'a'+10;if((unsigned char)(c-'A')<=25)return c-'A'+10;return ~0u;}
// 0x0000000140B4AC30
unsigned long long sub_0000000140B4AC30(const Source_BC4F70*source){const char*text=source->text;char c=*text;const char*next=text+1;char sign;for(;;){sign=c;if(!(c==' '||(unsigned char)(c-9)<=4))break;c=*next++;}if(c=='+'||c=='-')c=*next++;bool overflow=false;unsigned long long value=0;for(;;){auto digit=Digit_BC4F70(c);if(digit>=10)break;if(value<0x1999999999999999ull||(value==0x1999999999999999ull&&digit<=5))value=value*10+digit;else overflow=true;c=*next++;}if(overflow)value=~0ull;if(sign=='-'&&!overflow)value=0-value;return value;}
