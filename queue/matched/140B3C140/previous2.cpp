extern const char* const g_00000001416A6E30;   // 0x00000001416A6E30
// iblis: differs this caller proves the global is an eight-pointer table rather than only its first element.
extern const char* const g_00000001416A6E70;   // 0x00000001416A6E70
// iblis: differs this caller proves the global is an eight-pointer table rather than only its first element.
int sub_0000000140BC6020(const char*,const char*,unsigned long long); // 0x0000000140BC6020
// 0x0000000140B3C140
bool sub_0000000140B3C140(const char* pText,unsigned long long nLength,bool* pKind)
{
 for(unsigned long long i=0;i<8;++i)if(!sub_0000000140BC6020(pText,((const char* const*)&g_00000001416A6E30)[i],nLength)){*pKind=true;return true;}
 for(unsigned long long i=0;i<8;++i)if(!sub_0000000140BC6020(pText,((const char* const*)&g_00000001416A6E70)[i],nLength)){*pKind=false;return true;}
 return false;
}
