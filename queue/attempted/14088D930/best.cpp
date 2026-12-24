struct Element_14088D930{char data[0xc0];};struct Array_14088D930{Element_14088D930*p;long long n;unsigned long long cap:63;unsigned long long external:1;void Push(const Element_14088D930&);};
void sub_000000014088D9D0(Array_14088D930*,unsigned long long); // 0x000000014088D9D0
Element_14088D930* sub_000000014088E120(Element_14088D930*,const Element_14088D930&); // 0x000000014088E120
// 0x000000014088D930
void Array_14088D930::Push(const Element_14088D930&value){auto a=this;auto v=&value;unsigned long long index=v-a->p;auto count=a->n;auto capacity=a->cap;if(count==capacity){sub_000000014088D9D0(a,capacity+1);count=a->n;}auto dest=a->p+count;if(index<count)sub_000000014088E120(dest,a->p[index]);else sub_000000014088E120(dest,value);++a->n;}
