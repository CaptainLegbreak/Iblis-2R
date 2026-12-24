struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_1400357E0{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_1400357E0():pData(aBuffer),nSize(0),nCapacity(0x800000000000000Full){aBuffer[0]=0;}~String_1400357E0(){if(!(nCapacity&0x8000000000000000ull)){auto p=pData;sub_0000000140B3AC60()->Free(p);}}};
struct Owner{char prefix[0x30];const char*data;unsigned long long size;};struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
bool sub_0000000140B8E4B0(Manager*,Owner*,String_1400357E0*); // 0x0000000140B8E4B0
extern char g_0000000141DBBDA8[]; // 0x0000000141DBBDA8
// 0x0000000140CA9680
void sub_0000000140CA9680(Owner*self){String_1400357E0 result;auto manager=((Manager*)sub_0000000140B8B7B0());if(sub_0000000140B8E4B0(manager,self,&result))((String_1400357E0*)g_0000000141DBBDA8)->assign(self->data, self->size);}


