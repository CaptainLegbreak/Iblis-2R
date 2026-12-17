#include "D2Assert.h"
#include <string.h>
struct D2DataTablesStrc;
struct TableSlot_1402ECC50 {D2DataTablesStrc* tables;void* other;};
extern TableSlot_1402ECC50 g_aDataTables[4]; // 0x0000000141E14C40
struct Record_1402ECC50 {char bytes[160];};
struct Bucket_1402ECC50 {int count; Record_1402ECC50* Begin(){return reinterpret_cast<Record_1402ECC50*>(this+1);}};
struct Hash_1402ECC50 {char prefix[8];Bucket_1402ECC50* buckets[256];};
struct TableView_1402ECC50 {char prefix[0x14f8];Hash_1402ECC50* hash;};
inline unsigned ReadWord_1402ECC50(const char* p){unsigned v;memcpy(&v,p,4);return v;}
inline bool Equal_1402ECC50(const char* key,const char* input){D2_ASSERT(strlen(input)<=8);D2_ASSERT(strlen(key)<=8);return ReadWord_1402ECC50(input)==ReadWord_1402ECC50(key)&&ReadWord_1402ECC50(input+4)==ReadWord_1402ECC50(key+4);}
inline unsigned char HashKey_1402ECC50(const char* p){unsigned sum=0;while(*p){sum+=(unsigned char)*p;++p;}return (unsigned char)sum;}
// The actual table key contract compares eight readable bytes, including padding after NUL.
// 0x00000001402ECC50
Record_1402ECC50* sub_00000001402ECC50(unsigned char version,char* text){
 for(char* p=text;*p;++p){if((unsigned char)(*p-'a')<=25)*p-=32;}
 D2_ASSERT(version>=1&&version<=3);
 auto hash=reinterpret_cast<TableView_1402ECC50*>(g_aDataTables[version].tables)->hash;
 unsigned char sum=HashKey_1402ECC50(text);
 auto bucket=hash->buckets[(unsigned char)sum];
 int left=bucket->count;
 auto current=bucket->Begin();
 while(left>0){if(Equal_1402ECC50(current->bytes,text))return current;++current;--left;}
 return nullptr;
}
