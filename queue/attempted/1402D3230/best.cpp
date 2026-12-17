struct Record{int a,b,x,y;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int sub_00000001402D1180(unsigned char,void*,void*,void*,Record*,int,short,short,int,int,int); // 0x00000001402D1180
// Non-original physical Win64 formal view; unused positions2/9 are proven by incoming stack-slot gaps, not additional live data.
// 0x00000001402D3230
int sub_00000001402D3230(unsigned char kind,void*context,void*source,void*owner,Record*record,int six,short seven,short eight,int nine,int ten,int eleven){if(!record)return 0;int index=sub_00000001402D1030(owner,record->x,record->y);return sub_00000001402D1180(kind,context,source,owner,record,six,seven,static_cast<short>(index),eight,ten,eleven);}

