extern "C" __declspec(dllimport) long __stdcall SHGetFolderPathW(void*,int,void*,unsigned long,wchar_t*);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int,unsigned long,const wchar_t*,int,char*,int,const char*,int*);
// 0x0000000140B3B560
bool sub_0000000140B3B560(char* output,int capacity){
 wchar_t path[260];
 if(!capacity)return false;
 *output=0;
 if(SHGetFolderPathW(nullptr,5,nullptr,0,path)<0)return false;
 return WideCharToMultiByte(65001,0,path,-1,output,capacity,nullptr,nullptr)!=0;
}
