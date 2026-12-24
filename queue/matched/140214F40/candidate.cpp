#include "D2Assert.h"
struct Table25BE40 { char pad[0x270]; void* first; void* second; };
struct D2DataTablesSlotStrc { Table25BE40* table; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
struct NameTable_1407622C0;
int sub_00000001407622C0(NameTable_1407622C0* pThis, const char* szName);   // 0x00000001407622C0
// Non-original minimal physical table/output views; observed two signed-short lookup results.
// 0x0000000140214F40
void sub_0000000140214F40(unsigned char version,const char* text,void* destination,int offset){
 if(!destination)return;
 D2_ASSERT(version>=1 && version<=3);
 auto table=g_aDataTables[version].table;
 auto out=(short*)((char*)destination+offset);
 *(unsigned int*)out=0xFFFFFFFF;
 if(text && *text){
  out[0]=sub_00000001407622C0((NameTable_1407622C0*)table->first, text);
  if(out[0]>=0)out[1]=0;
  else {
   out[0]=sub_00000001407622C0((NameTable_1407622C0*)table->second, text);
   if(out[0]>=0)out[1]=1;
  }
 }
}
