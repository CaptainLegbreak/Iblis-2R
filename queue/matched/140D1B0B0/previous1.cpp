struct Element_140D1B220{char data[0x1E8];};
struct Grow_0000000140D1B220{Element_140D1B220* pData;unsigned long long nSize;unsigned long long nCapacity; Element_140D1B220* End(){return pData+nSize;} unsigned long long IndexOf(const Element_140D1B220* p){return p-pData;} void Append(const Element_140D1B220*);};
void sub_0000000140D1B220(Grow_0000000140D1B220*,unsigned long long); // 0x0000000140D1B220
void sub_0000000140CBDF60(Element_140D1B220*,const Element_140D1B220*); // 0x0000000140CBDF60
// iblis: differs this unit's own view of the types; same registers and sizes
// Inferred alias-safe copy append; retain the source element index across growth.
// 0x0000000140D1B0B0
void Grow_0000000140D1B220::Append(const Element_140D1B220* source){auto self=this;unsigned long long index=IndexOf(source);auto capacity=self->nCapacity&0x7fffffffffffffffull;if(self->nSize==capacity)sub_0000000140D1B220(self,capacity+1);auto dest=self->End();
    [&]() -> void
    {
        if(index<self->nSize)source=self->pData+index;sub_0000000140CBDF60(dest,source);++self->nSize;
    }();
}
