// Non-original partial item/table layouts, restricted to observed members.
struct Unit { unsigned type,index; char pad[0x1b5]; unsigned char version; };
struct Record_14025BCE0 { char data[0x1C0]; };
struct Record_14026DAD0 { char aData[0xE8]; };
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
Record_14026DAD0* sub_000000014026DAD0(unsigned char,int); // 0x000000014026DAD0
int sub_00000001402852F0(void*,Unit*,int,int,int,int,int); // 0x00000001402852F0
inline void Dimensions(Unit* item,unsigned char* x,unsigned char* y){
 if(item->type==4){auto record=sub_000000014025BCE0(item->version,item->index);if(record){*x=(unsigned char)record->data[0x11e];*y=(unsigned char)record->data[0x11f];}}
}
// 0x0000000140287420
int sub_0000000140287420(void* inventory,Unit* item,int slot){
 if(!item||item->type!=4)return 0;
 auto record=sub_000000014025BCE0(item->version,item->index);
 int code=-1; if(record)code=*(short*)&record->data[0x12e];
 auto type=sub_000000014026DAD0(item->version,code);
 if(!type||!type->aData[0x17])return 0;
 // The retail accessor leaves outputs untouched on failure; preserve that contract.
 unsigned char x,y;Dimensions(item,&x,&y);
 if(x!=1||y!=x)return 0;
 if(!inventory||item->type!=4)return 0; int result=0; if((unsigned)slot<=15)result=sub_00000001402852F0(inventory,item,slot,0,1,0,0); return result;
}
