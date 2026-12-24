using U64=unsigned long long;
struct Vec2{float x,y;};
struct Record{void*a,*b,*c;Vec2 position;};
struct Owner{char prefix[24];Record*data;unsigned count;Record& At(unsigned index){return data[index];}};
// 0x0000000140F609C0
bool sub_0000000140F609C0(Owner*self,unsigned index,void**a,void**b,void**c,Vec2*out,unsigned flags){auto data=self->data;auto count=self->count;if(data&&count){bool hasA=(flags&1)!=0,hasB=((flags>>1)&1)!=0,hasC=((flags>>2)&1)!=0;index=(count-1)<index?count-1:index;auto av=hasA?self->At(index).a:nullptr;auto bv=hasB?self->At(index).b:nullptr;auto cv=hasC?self->At(index).c:nullptr;*a=av;*b=bv;*c=cv;*out=self->At(index).position;return av||bv||cv;}*a=nullptr;*b=nullptr;*c=nullptr;*out=Vec2{0,0};return false;}
