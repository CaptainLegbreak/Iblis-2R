struct Entry_1402D3390{int unknown,value,x,y;};
short sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int sub_00000001402D1180(unsigned char,void*,void*,void*,Entry_1402D3390*,int,short,short,int,int,int); // 0x00000001402D1180
// Inferred record forwarding wrapper. Unused second input remains conservative; nested callee second formal is unresolved.
// 0x00000001402D3390
int sub_00000001402D3390(unsigned char version,void* unused,void* third,void* fourth,Entry_1402D3390* entry,int a,short b,void*,void*,int c,int d){if(!entry)return 0;short converted=sub_00000001402D1030(fourth,entry->x,entry->y);return sub_00000001402D1180(version,unused,third,fourth,entry,a,b,converted,entry->value,c,d);}
