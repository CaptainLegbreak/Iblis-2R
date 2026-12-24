struct Unit;
unsigned short sub_000000014022EFB0(Unit*); // 0x000000014022EFB0
void sub_000000014075C470(void*,unsigned,int); // 0x000000014075C470
inline unsigned Clamp(unsigned value,unsigned maximum){unsigned low=value>0?(unsigned)value:0;return low<maximum?low:maximum;}
// 0x0000000140232F00
void sub_0000000140232F00(Unit* item,void* writer,int compact){if(!compact){sub_000000014075C470(writer,Clamp(sub_000000014022EFB0(item),1023),10);}else{sub_000000014075C470(writer,Clamp(sub_000000014022EFB0(item)>=100?1:0,1),1);if(sub_000000014022EFB0(item)>=100)sub_000000014075C470(writer,Clamp((int)sub_000000014022EFB0(item)-99,3),2);else sub_000000014075C470(writer,Clamp(sub_000000014022EFB0(item),3),2);}}
