extern const char* const g_00000001415C0EC0;   // 0x00000001415C0EC0
extern const char* const g_00000001415C0F00;   // 0x00000001415C0F00
int sub_0000000140B4BC80(const char*,const char*,unsigned long long); // 0x0000000140B4BC80
// 0x0000000140AC2180
bool sub_0000000140AC2180(const char* pText,unsigned long long nLength,bool* pKind)
{
 for(unsigned long long i=0;i<8;++i)if(!sub_0000000140B4BC80(pText,((const char* const*)&g_00000001415C0EC0)[i],nLength)){*pKind=true;return true;}
 for(unsigned long long i=0;i<8;++i)if(!sub_0000000140B4BC80(pText,((const char* const*)&g_00000001415C0F00)[i],nLength)){*pKind=false;return true;}
 return false;
}
