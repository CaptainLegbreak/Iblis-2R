struct Element_1408FEED0{char data[0xc0];};struct Array_1408FEED0{Element_1408FEED0*p;long long n;unsigned long long cap:63;unsigned long long external:1;void Push(const Element_1408FEED0&);};
void sub_00000001408FEF70(Array_1408FEED0*,unsigned long long); // 0x00000001408FEF70
Element_1408FEED0* sub_00000001408FF6C0(Element_1408FEED0*,const Element_1408FEED0&); // 0x00000001408FF6C0
// 0x00000001408FEED0
void Array_1408FEED0::Push(const Element_1408FEED0&value){auto a=this;auto v=&value;unsigned long long index=v-a->p;auto count=a->n;auto capacity=a->cap;if(count==capacity){sub_00000001408FEF70(a,capacity+1);count=a->n;}auto dest=a->p+count;if(index<count)sub_00000001408FF6C0(dest,a->p[index]);else sub_00000001408FF6C0(dest,value);++a->n;}
