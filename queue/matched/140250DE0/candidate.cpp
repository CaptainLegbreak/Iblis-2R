// Non-original partial extended stat-list and insertion return views.
struct Range{int* first;int* last;int* end;};struct IntArray_140250D70{int* pData;unsigned long long nCount;Range Insert(int*,unsigned long long); // 0x0000000140256C20
};struct List{char pad[0x1c];int flags;char p[0xe0];IntArray_140250D70 array;};struct Record_1400F94C0{char aData[0x144];};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250D70(IntArray_140250D70*,int); // 0x0000000140250D70
// 0x0000000140250DE0
void sub_0000000140250DE0(unsigned char version,List* list,unsigned key){if(list->flags>=0)return;int id=(unsigned short)((int)key>>16);switch(id){case 6:case 8:case 10:case 13:case 14:return;default:break;}auto record=sub_00000001400F94C0(version,id);if(!record||!(record->aData[5]&8))return;int index=sub_0000000140250D70(&list->array,key);if(index<0)return;auto range=list->array.Insert(list->array.pData+index,1);if(range.first==range.last)*range.last=key;else *range.first=key;}
