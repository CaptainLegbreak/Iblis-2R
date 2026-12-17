struct Game;struct Unit;
void sub_00000001403C9CA0(Game*,Unit*,int,int); // 0x00000001403C9CA0
void sub_00000001403B6C30(Game*,Unit*,int,int,int,int,int,int,int,void*); // 0x00000001403B6C30
// 0x00000001403B6D00
void sub_00000001403B6D00(Game* game,Unit* unit,int arg3,int arg4,int arg5,int,int arg7,void* arg8,const short* ids,const short* values){if(ids[0]>=0&&values[0]>0){sub_00000001403C9CA0(game,unit,1,arg7);auto apply=[game,unit,arg3,arg4,arg5,arg7,arg8](int id,int value){sub_00000001403B6C30(game,unit,id,arg3,arg4,arg5,value,1,arg7,arg8);};for(__int64 i=0;i<4;++i){if(ids[i]<0&&values[i]<=0)break;apply(ids[i],values[i]);}}
}
