struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_140035890{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];String_140035890():pData(aBuffer),nSize(0),nCapacity(0x800000000000000Full){aBuffer[0]=0;}~String_140035890(){if(!(nCapacity&0x8000000000000000ull)){auto p=pData;sub_0000000140BB4BD0()->Free(p);}}};
struct Owner{char prefix[0x30];const char*data;unsigned long long size;};struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
bool sub_0000000140C09180(Manager*,Owner*,String_140035890*); // 0x0000000140C09180
extern char g_0000000141EAB180[]; // 0x0000000141EAB180
// 0x0000000140D2C2C0
void sub_0000000140D2C2C0(Owner*self){String_140035890 result;auto manager=((Manager*)sub_0000000140C062C0());if(sub_0000000140C09180(manager,self,&result))((String_140035890*)g_0000000141EAB180)->assign(self->data, self->size);}


