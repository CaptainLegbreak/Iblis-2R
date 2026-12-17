struct Entry_1406B2160 { void* pUnused; const char* pName; };
struct Vector_1406B2160 { Entry_1406B2160** pData; unsigned long long nCount; };
struct Object_1406B2160 { char unk0[0x58]; Vector_1406B2160 entries; };
void sub_0000000140668310(Vector_1406B2160*,Entry_1406B2160**); // 0x0000000140668310
// 0x00000001406B5DB0
void sub_00000001406B5DB0(void*,Object_1406B2160* pObject)
{
 Vector_1406B2160* pEntries=&pObject->entries;
 Entry_1406B2160** ppEnd=pEntries->pData+pEntries->nCount;
 for(Entry_1406B2160** pp=pEntries->pData;pp!=ppEnd;++pp) {
  const char* pLeft=(*pp)->pName; const char* pRight="Indicator";
  unsigned int nLeft=(unsigned char)*pLeft++; unsigned int nRight=(unsigned char)*pRight++;
  while(nLeft) { if(nLeft!=nRight) break; nLeft=(unsigned char)*pLeft++; nRight=(unsigned char)*pRight++; }
  if(nLeft==nRight) { sub_0000000140668310(pEntries,pp); return; }
 }
}


