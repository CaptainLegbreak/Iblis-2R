struct Owner_1402CA680;struct Data_1402CA680{int n0;};
Data_1402CA680* sub_00000001402CA680(unsigned char,Owner_1402CA680*,int); // 0x00000001402CA680
// iblis: differs actual call passes full observed version byte ECX, not an opaque context pointer; matched fallback ultimately calls the version/id table lookup.
struct Item258290;
struct Owner258290{char p0[0x868];Item258290* first;};
struct Item258290{char p0[0xC];int value;char p10[0x1A8];Item258290* next;char p1C0[8];Owner258290* owner;char p1D0[0x28];int id,cooldown;};
Item258290* sub_0000000140258560(unsigned char,Owner258290*,int); // 0x0000000140258560
// iblis: differs the same object under the type this unit uses
inline void Add(Item258290* p,int delta){int value=p->value+delta;if (value>0)
{
    p->value=value;
}
else
{
    p->value=0;
}p->cooldown=10;}
// 0x0000000140258290
void sub_0000000140258290(unsigned char version,Item258290* item,int delta){Add(item,delta);auto local1 = sub_00000001402CA680(version,(Owner_1402CA680*)item->owner,item->id);
auto ids=(int*)local1;for(int i=0;i<8;++i){int id=ids[i];if((ids[i])){auto p=item->owner->first;while(p && p->id!=id)p=p->next;if(!p)p=sub_0000000140258560(version,item->owner,id);Add(p,delta);}}}
