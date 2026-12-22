#include "D2Assert.h"
struct Table25BE40 { char pad[0x2A8]; void* first; void* second; };
struct D2DataTablesSlotStrc { Table25BE40* table; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
struct NameTable_1407D3200;
int sub_00000001407D3200(NameTable_1407D3200* pThis, const char* szName);   // 0x00000001407D3200
// Non-original minimal physical table/output views; observed two signed-short lookup results.
// 0x000000014025BE40
void sub_000000014025BE40(unsigned char version,const char* text,void* destination,int offset){
 if(!destination)return;
 D2_ASSERT(version>=1 && version<=3);
 auto table=g_aDataTables[version].table;
 auto out=(short*)((char*)destination+offset);
 *(unsigned int*)out=0xFFFFFFFF;
 if(text && *text){
  out[0]=sub_00000001407D3200((NameTable_1407D3200*)table->first, text);
  if(out[0]>=0)out[1]=0;
  else {
   out[0]=sub_00000001407D3200((NameTable_1407D3200*)table->second, text);
   if(out[0]>=0)out[1]=1;
  }
 }
}

