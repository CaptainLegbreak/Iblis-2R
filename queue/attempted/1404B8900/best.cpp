struct Game;struct Unit;
void sub_00000001404B8710(Unit*,int,unsigned char,int); // 0x00000001404B8710
int sub_000000014042D270(Game*,Unit*,int,int,unsigned char,int,unsigned short); // 0x000000014042D270
void sub_00000001404B87C0(Game*,Unit*); // 0x00000001404B87C0
// 0x00000001404B8900
bool sub_00000001404B8900(Game* pGame,Unit* pUnit,int nA,int nB,int nC,unsigned char bD,int nE,unsigned char bF,int nG)
{
 sub_00000001404B8710(pUnit,nE,bF,nG);
 if(sub_000000014042D270(pGame,pUnit,nA,nB,bD,nC,4)){sub_00000001404B87C0(pGame,pUnit);return true;}return false;
}
