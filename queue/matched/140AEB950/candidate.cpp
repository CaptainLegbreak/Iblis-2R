extern "C" __declspec(dllimport) unsigned long WaitForSingleObject(void*,unsigned long);
extern "C" __declspec(dllimport) unsigned long GetLastError();
void sub_0000000140B57020(const char*,int,const char*,int,const char*,...); // 0x0000000140B57020
struct Lock_140AEB950{void* hMutex;};
// 0x0000000140AEB950
bool sub_0000000140AEB950(Lock_140AEB950* pThis,unsigned int nMode){if(nMode==4 || nMode==5)return true;unsigned long nResult=WaitForSingleObject(pThis->hMutex,0xFFFFFFFF);if(nResult==0 || nResult==0x80)return true;if(nResult!=0x102){if(nResult==0xFFFFFFFF){unsigned long nError=GetLastError();sub_0000000140B57020("casc",4,"<>",0,"Failed to acquire index writer lock. Error (%d)",nError);return false;}}else{sub_0000000140B57020("casc",4,"<>",0,"Timed out when trying to acquire index writer lock.");}return false;}

