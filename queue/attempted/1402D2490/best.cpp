struct Object2D22D0{int type,id,x,y;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int sub_00000001402D1180(unsigned char,void*,void*,void*,Object2D22D0*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// Non-original observed eleven-slot wrapper ABI; second and eighth incoming slots unused, fifth object and ninth scalar select generated coordinate value.
// 0x00000001402D2490
int sub_00000001402D2490(unsigned char version,void* unused,void* a,void* b,Object2D22D0* object,int p,unsigned short q,void* unused8,int value,int r,int s){if(!object)return 0;if(!value)value=sub_00000001402D1030(b,object->x,object->y);return sub_00000001402D1180(version,nullptr,a,b,object,p,q,(unsigned short)object->id,value,r,s);}
