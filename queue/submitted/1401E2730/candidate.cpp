struct Unit;
struct Widget;
struct Node_1401E2730 { int nId; char unk4[4]; unsigned char bEnabled;char unk9;unsigned char nType;char unkB[5];Node_1401E2730* pNext; };
struct Data_1401E2730 { char unk0[0x68]; Node_1401E2730* pList; };
extern int g_PlayerIndex; // 0x0000000141DD2314
Unit* sub_000000014006B290(int); // 0x000000014006B290
Widget* sub_00000001401A98F0(); // 0x00000001401A98F0
bool sub_00000001401A9560(Widget*); // 0x00000001401A9560
void* GetPlayerData(Unit*); // 0x0000000140236970
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// non-original: a template preserves the two separately inlined enabled/disabled traversals.
template<bool Enabled> static __forceinline Unit* FindNode_1401E2730(Unit* pPlayer)
{
 Node_1401E2730* p=((Data_1401E2730*)GetPlayerData(pPlayer))->pList;
 while(p){
  if(p->nType==1 && (Enabled ? p->bEnabled!=0 : p->bEnabled==0))return CLIENT_FindUnit(p->nId,0);
  p=p->pNext;
 }
 return nullptr;
}
// 0x00000001401E2730
Unit* sub_00000001401E2730()
{
 Unit* pPlayer=sub_000000014006B290(g_PlayerIndex);
 if(!pPlayer)return nullptr;
 Widget* pRoot=sub_00000001401A98F0();
 if(pRoot && sub_00000001401A9560(pRoot))return FindNode_1401E2730<true>(pPlayer);
 return FindNode_1401E2730<false>(pPlayer);
}

