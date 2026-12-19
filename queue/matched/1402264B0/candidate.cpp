struct Unit;
struct Widget;
struct Node_1402264B0 { int nId; char unk4[4]; unsigned char bEnabled;char unk9;unsigned char nType;char unkB[5];Node_1402264B0* pNext; };
struct Data_1402264B0 { char unk0[0x68]; Node_1402264B0* pList; };
extern int g_PlayerIndex; // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
Widget* sub_00000001401EBEC0(); // 0x00000001401EBEC0
bool sub_00000001401EBB30(Widget*); // 0x00000001401EBB30
void* GetPlayerData(Unit*); // 0x000000014027D6D0
Unit* sub_000000014006DD30(int,int); // 0x000000014006DD30
// non-original: a template preserves the two separately inlined enabled/disabled traversals.
template<bool Enabled> static __forceinline Unit* FindNode_1402264B0(Unit* pPlayer)
{
 Node_1402264B0* p=((Data_1402264B0*)GetPlayerData(pPlayer))->pList;
 while(p){
  if(p->nType==1 && (Enabled ? p->bEnabled!=0 : p->bEnabled==0))return sub_000000014006DD30(p->nId,0);
  p=p->pNext;
 }
 return nullptr;
}
// 0x00000001402264B0
Unit* sub_00000001402264B0()
{
 Unit* pPlayer=sub_0000000140073B10(g_PlayerIndex);
 if(!pPlayer)return nullptr;
 Widget* pRoot=sub_00000001401EBEC0();
 if(pRoot && sub_00000001401EBB30(pRoot))return FindNode_1402264B0<true>(pPlayer);
 return FindNode_1402264B0<false>(pPlayer);
}

