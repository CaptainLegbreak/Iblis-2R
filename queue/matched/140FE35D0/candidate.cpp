struct View_FE35D0{char*data;unsigned int count,stride;View_FE35D0(const View_FE35D0&source,unsigned int first,unsigned int last):data(source.data+(unsigned int)(source.stride*first)),count(last-first),stride(source.stride){}};
struct Visitor_FE35D0{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Invoke(View_FE35D0*,View_FE35D0*,View_FE35D0*,View_FE35D0*,unsigned int);};
// Non-original inferred strided-view slices and observed virtual visitor interface.32-bit byte-offset product is preserved before widening.
// 0x0000000140FE35D0
bool sub_0000000140FE35D0(const View_FE35D0*a,const View_FE35D0*b,const View_FE35D0*c,const View_FE35D0*d,unsigned int mode,unsigned int first,unsigned int last,Visitor_FE35D0*visitor){View_FE35D0 sa(*a,first,last);View_FE35D0 sb(*b,first,last);View_FE35D0 sd(*d,first,last);View_FE35D0 sc(*c,first,last);visitor->Invoke(&sa,&sb,&sc,&sd,mode);return true;}
