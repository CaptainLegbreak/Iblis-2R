struct Element_140C98550{char data[0x1E8];};
struct Array_140C988F0{Element_140C98550* pData;unsigned long long nSize;unsigned long long nCapacity; Element_140C98550* End(){return pData+nSize;} unsigned long long IndexOf(const Element_140C98550* p){return p-pData;} void Append(const Element_140C98550*);};
void sub_0000000140C98550(Array_140C988F0* pThis, unsigned long long nCount);   // 0x0000000140C98550
void sub_0000000140C42D80(Element_140C98550*,const Element_140C98550*); // 0x0000000140C42D80
// iblis: differs this unit's own view of the types; same registers and sizes
// Inferred alias-safe copy append; retain the source element index across growth.
// 0x0000000140C983E0
void Array_140C988F0::Append(const Element_140C98550* source){auto self=this;unsigned long long index=IndexOf(source);auto capacity=self->nCapacity&0x7fffffffffffffffull;if(self->nSize==capacity)sub_0000000140C98550(self, capacity+1);auto dest=self->End();
    [&]() -> void
    {
        if(index<self->nSize)source=self->pData+index;sub_0000000140C42D80(dest,source);++self->nSize;
    }();
}
