struct Game463770;struct Unit463770;
struct Packet463770{int type,pad4;Unit463770* unit;char p10[0x10];int value,x,y,dx,dy;char p34[8];int a,b;char p44[0x2C];int flag,index;char p78[0x20];};
int sub_00000001403B4750(Game463770*,Unit463770*,int*,int*); // 0x00000001403B4750
void sub_0000000140407790(Game463770*,Packet463770*); // 0x0000000140407790
extern const int g_0000000141733F60[8]; // 0x0000000141733F60
// Non-original152-byte live spawn-packet model preserves observed offsets, zeroed extent and index/direction fields.
// 0x0000000140463770
int sub_0000000140463770(Game463770* game,Unit463770* unit,int value,int count,int a,int b){Packet463770 args={};args.type=3;args.unit=unit;args.value=value;args.a=a;args.b=b;args.flag=1;if(!sub_00000001403B4750(game,unit,&args.x,&args.y))return 0;for(int i=0;i<count;++i){args.index=i;auto direction=i&3;args.dx=g_0000000141733F60[direction];args.dy=g_0000000141733F60[direction+4];sub_0000000140407790(game,&args);}return 1;}

