// Non-original observed row/control prefixes; actual3384B0 and3392D0 boundaries remain external.
struct Value{char data[0x780];};struct Row{int type,id,coordinate;unsigned char flag;char pad[3];Value value;};struct Array{Row* data;unsigned long long count;Row& operator[](long long index){return data[index];}};struct Owner{char pad[0x5ba8];Array rows;};
bool sub_00000001403384B0(Owner*,unsigned char,int*,int,int,Value*); // 0x00000001403384B0
Row* sub_00000001403392D0(Array*,Row*); // 0x00000001403392D0
// 0x0000000140339140
void sub_0000000140339140(Owner* owner){for(int index=(int)owner->rows.count-1;index>=0;--index){auto& row=owner->rows[index];if(sub_00000001403384B0(owner,row.flag,&row.coordinate,row.type,row.id,&row.value))sub_00000001403392D0(&owner->rows,owner->rows.data+index);}}
