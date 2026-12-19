#include <string.h>
// Strict four-component decimal IPv4 parser. Output is published only after all components are valid.
// 0x000000014081C2E0
int sub_000000014081C2E0(const char* text,unsigned int* result){unsigned char bytes[4];int c=(signed char)*text;unsigned char* part=bytes;int count=0;++text;int active=0;*part=(unsigned char)count;if(!c)return 0;do{if((unsigned int)(c-'0')<=9){int value=*part*10+c-'0';if(value>255)return 0;if(!active){++count;if(count>4)return 0;active=1;}*part=(unsigned char)value;}else{if(c!='.'||!active||count==4)return 0;++part;*part=0;active=0;}c=(signed char)*text++;}while(c);if(count<4)return 0;memcpy(result,bytes,4);return 1;}


