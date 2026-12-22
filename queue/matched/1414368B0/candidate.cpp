#include <string.h>
#pragma intrinsic(strlen)
inline unsigned long long Length_1414368B0(const char* p){return strlen(p);}
inline bool Alnum_1414368B0(const char* p,int n){long long nCount=n;if(n<=0)return true;for(long long i=0;i<nCount;++i){unsigned char c=p[i];if((unsigned char)(c-'a')<=25 || (unsigned char)(c-'A')<=25 || (unsigned char)((p[i])-'0')<=9)continue;return false;}return true;}
// 0x00000001414368B0
bool sub_00000001414368B0(const char* p,int nLength)
{
 if(nLength<0)nLength=(int)Length_1414368B0(p);
 if((unsigned int)(nLength-5)<=3 && Alnum_1414368B0(p,nLength))return true;
 if(nLength==4 && (unsigned char)(p[0]-'0')<=9 && Alnum_1414368B0(p+1,3))return true;
 return false;
}

