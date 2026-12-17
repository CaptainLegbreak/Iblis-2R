inline char Lower(int ch){return (unsigned)((char)ch-'A')<=25?(unsigned char)(ch+32):ch;}
// non-original: one-pointer read cursors model each actual character read/advance independently; no additional fields or accesses.
struct CharCursor{const char*position;unsigned char Next(){return(unsigned char)*position++;}};
inline int Compare(const char*left,const char*right){CharCursor first{left},second{right};int a,b;do{a=(unsigned char)Lower(first.Next());b=(unsigned char)Lower(second.Next());}while(a&&a==b);return a-b;}
// 0x00000001404C2950
int sub_00000001404C2950(const char*text){if(!Compare(text,"JP"))return 1;if(!Compare(text,"SA"))return 2;if(!Compare(text,"KR"))return 4;int result=0;if(!Compare(text,"GB"))result=8;return result;}
