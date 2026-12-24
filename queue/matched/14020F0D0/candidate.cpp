struct IntArray_14020B9D0 { int* pData; unsigned long long nCount; };
struct Stats_14020F0D0 { char unk0[0x1C]; int nFlags; char unk20[0x10]; IntArray_14020B9D0 values; char unk40[0x80]; IntArray_14020B9D0 ids; };
struct Unit_14020F0D0 { char unk0[0x88]; Stats_14020F0D0* pStats; };
struct Entry_14020F0D0 { int nKey,nValue; };
int sub_000000014020B9D0(IntArray_14020B9D0*,int); // 0x000000014020B9D0
Entry_14020F0D0* sub_000000014020B870(IntArray_14020B9D0*,int); // 0x000000014020B870
void sub_00000001402F1020(Unit_14020F0D0*,int,int,void*,unsigned short); // 0x00000001402F1020
// 0x000000014020F0D0
void sub_000000014020F0D0(Unit_14020F0D0* pUnit,void* pValue,int nStat)
{
 if (!pUnit) return;
 Stats_14020F0D0* pStats=pUnit->pStats;
 if (pStats && pStats->nFlags<0) {
  int nKey=nStat<<16;
  if (sub_000000014020B9D0(&pStats->ids,nKey)==-1) {
   Entry_14020F0D0* pEntry=sub_000000014020B870(&pStats->values,nKey);
   if (pEntry) sub_00000001402F1020(pUnit,nStat,pEntry->nValue,pValue,0);
  }
 }
}
