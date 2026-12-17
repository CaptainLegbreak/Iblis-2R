struct Owner_140304C30;
void sub_00000001402F3BA0(unsigned char,Owner_140304C30*,int,int,int,int,bool); // 0x00000001402F3BA0
struct Row_140302990{int nKind,nExtra,nColumn,nRow;};
extern const Row_140302990 g_0000000141730F80[9]; // 0x0000000141730F80
// 0x0000000140302990
void sub_0000000140302990(unsigned char slot,Owner_140304C30* p){for(auto row=g_0000000141730F80;row<g_0000000141730F80+9;++row)sub_00000001402F3BA0(slot,p,row->nColumn,row->nRow,row->nKind,row->nExtra,false);sub_00000001402F3BA0(slot,p,4,4,0x18A,-1,false);}
