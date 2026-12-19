struct IntArray_140250D70 { int* pData; unsigned long long nCount; };
struct Stats_140254F10 { char unk0[0x1C]; int nFlags; char unk20[0x10]; IntArray_140250D70 values; char unk40[0xC0]; IntArray_140250D70 ids; };
struct Unit_140254F10 { char unk0[0x88]; Stats_140254F10* pStats; };
struct Entry_140254F10 { int nKey,nValue; };
int sub_0000000140250D70(IntArray_140250D70*,int); // 0x0000000140250D70
Entry_140254F10* sub_0000000140250C10(IntArray_140250D70*,int); // 0x0000000140250C10
void sub_000000014033BC50(Unit_140254F10*,int,int,void*,unsigned short); // 0x000000014033BC50
// 0x0000000140254F10
void sub_0000000140254F10(Unit_140254F10* pUnit,void* pValue,int nStat)
{
 if (!pUnit) return;
 Stats_140254F10* pStats=pUnit->pStats;
 if (pStats && pStats->nFlags<0) {
  int nKey=nStat<<16;
  if (sub_0000000140250D70(&pStats->ids,nKey)==-1) {
   Entry_140254F10* pEntry=sub_0000000140250C10(&pStats->values,nKey);
   if (pEntry) sub_000000014033BC50(pUnit,nStat,pEntry->nValue,pValue,0);
  }
 }
}
