// Non-original observed row/control prefixes; actual3384B0 and3392D0 boundaries remain external.
struct Value{char data[0x700];};struct Row{int type,id,coordinate;unsigned char flag;char pad[3];Value value;};struct Array{Row* data;unsigned long long count;Row& operator[](long long index){return data[index];}};struct Owner{char pad[0x5ba8];Array rows;};
bool sub_00000001402EDFC0(Owner*,unsigned char,int*,int,int,Value*); // 0x00000001402EDFC0
Row* sub_00000001402EED40(Array*,Row*); // 0x00000001402EED40
// 0x00000001402EEB30
void sub_00000001402EEB30(Owner* owner){auto& vRef = owner->rows;
    for(int index=(int)vRef.count-1;index>=0;--index){auto& row=vRef[index];if(sub_00000001402EDFC0(owner,row.flag,&row.coordinate,row.type,row.id,&row.value))sub_00000001402EED40(&vRef,vRef.data+index);}}
