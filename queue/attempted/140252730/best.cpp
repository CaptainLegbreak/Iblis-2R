// Non-original partial stat propagation list/record models; same full version/stat lookup ABI.
struct Record_1400F94C0{char aData[0x144];};struct List{char pad[8];int type;char p[0x10];int flags;char pad20[0x58];List* parent;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
void sub_0000000140251340(List*,unsigned,int,void*); // 0x0000000140251340
void sub_0000000140250F90(List*,unsigned,int,Record_1400F94C0*,void*); // 0x0000000140250F90
void sub_00000001402523D0(List*,unsigned,Record_1400F94C0*,void*); // 0x00000001402523D0
// 0x0000000140252730
void sub_0000000140252730(unsigned char version,List* list,unsigned key,int value,void* context){if(!value)return;unsigned short id=(short)(key>>16);auto record=sub_00000001400F94C0(version,id);if(!record)return;if(list->flags&0x2000)return;auto current=list;if(list->flags>=0)current=list->parent;if(!current)return;unsigned long long damage=record->aData[4]&4;do{if(current->type==0&&((unsigned)(id-57)<=2||id==326))sub_0000000140251340(current,key,value,context);if(!record->aData[0x4d]&&!record->aData[0x4e])sub_0000000140250F90(current,key,value,record,context);else sub_00000001402523D0(current,key,record,context);auto previous=current;current=current->parent;auto flags=previous->flags;if(flags&0x2000)break;if(damage&&(flags&0x40000000))break;}while(current);}
