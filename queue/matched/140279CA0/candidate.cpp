struct Unit;
unsigned short sub_0000000140275C80(Unit*); // 0x0000000140275C80
void sub_00000001407CD3B0(void*,unsigned,int); // 0x00000001407CD3B0
inline unsigned Clamp(unsigned value,unsigned maximum){unsigned low=value>0?(unsigned)value:0;return low<maximum?low:maximum;}
// 0x0000000140279CA0
void sub_0000000140279CA0(Unit* item,void* writer,int compact){if(!compact){sub_00000001407CD3B0(writer,Clamp(sub_0000000140275C80(item),1023),10);}else{sub_00000001407CD3B0(writer,Clamp(sub_0000000140275C80(item)>=100?1:0,1),1);if(sub_0000000140275C80(item)>=100)sub_00000001407CD3B0(writer,Clamp((int)sub_0000000140275C80(item)-99,3),2);else sub_00000001407CD3B0(writer,Clamp(sub_0000000140275C80(item),3),2);}}
