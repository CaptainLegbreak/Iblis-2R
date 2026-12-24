// Non-original partial extended stat-list and insertion return views.
struct Range{int* first;int* last;int* end;};struct IntArray_14020B9D0{int* pData;unsigned long long nCount;Range Insert(int*,unsigned long long); // 0x0000000140210350
};struct List{char pad[0x1c];int flags;char p[0xA0];IntArray_14020B9D0 array;};struct Record_1400DD5D0{char aData[0x144];};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020B9D0(IntArray_14020B9D0*,int); // 0x000000014020B9D0
// 0x000000014020BA40
void sub_000000014020BA40(unsigned char version,List* list,unsigned key){if(list->flags>=0)return;int id=(unsigned short)((int)key>>16);switch(id){case 6:case 8:case 10:case 13:case 14:return;default:break;}auto record=sub_00000001400DD5D0(version,id);if(!record||!(record->aData[5]&8))return;int index=sub_000000014020B9D0(&list->array,key);if(index<0)return;auto range=list->array.Insert(list->array.pData+index,1);if(range.first==range.last)*range.last=key;else *range.first=key;}
