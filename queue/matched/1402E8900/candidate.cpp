// iblis: std:c++17
// Non-original ordinary const-reference minimum; standard header is unavailable in this setup.
inline const unsigned long long& Minimum(const unsigned long long&a,const unsigned long long&b){return b<a?b:a;}
extern "C" void* memset(void*,int,unsigned long long);
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" unsigned long long strlen(const char*);
extern "C" int strcmp(const char*,const char*);
extern "C" long _InterlockedExchangeAdd(long volatile*,long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct _RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct IAllocator_415AEB00{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct File{char data[0xA8];};
struct Cache{char path[260];long refs;File*file;Cache*next;};
extern Cache* g_0000000141EDBB78; // 0x0000000141EDBB78
extern _RTL_SRWLOCK g_0000000141E15568; // 0x0000000141E15568
void sub_00000001402E7CD0(unsigned char,File*,const char*); // 0x00000001402E7CD0
// Complete source LoadDrlgFile: modern bounded path-copy and dataset argument retained.
inline void CopyPath(char*dst,const char*src){auto length=Minimum(static_cast<unsigned long long>(259),strlen(src));memcpy(dst,src,length);dst[length]=0;}
// 0x00000001402E8900
void sub_00000001402E8900(unsigned char version,File**out,const char*path){AcquireSRWLockExclusive(&g_0000000141E15568);auto found=g_0000000141EDBB78;while(found){if(!strcmp(found->path,path))break;found=found->next;}if(found){_InterlockedExchangeAdd(&found->refs,1);*out=found->file;}else{auto fresh=static_cast<Cache*>(sub_0000000140BB4BD0()->Alloc(sizeof(Cache),16));*out=static_cast<File*>(sub_0000000140BB4BD0()->Alloc(sizeof(File),16));memset(*out,0,sizeof(File));CopyPath(fresh->path,path);fresh->refs=1;fresh->file=*out;fresh->next=g_0000000141EDBB78;auto file=*out;g_0000000141EDBB78=fresh;sub_00000001402E7CD0(version,file,path);}ReleaseSRWLockExclusive(&g_0000000141E15568);}


