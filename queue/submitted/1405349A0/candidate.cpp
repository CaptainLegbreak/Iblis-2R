struct Element_1405355E0{char data[0xb8];};
struct Grow_00000001405355E0{Element_1405355E0* pData;unsigned long long nSize;unsigned long long nCapacity; Element_1405355E0* End(){return pData+nSize;} unsigned long long IndexOf(const Element_1405355E0* p){return p-pData;} void sub_00000001405349A0(const Element_1405355E0*);};
struct Vector_1405355E0
{
    void Reserve(unsigned long long); // 0x00000001405355E0
};
void sub_0000000140111C30(Element_1405355E0*,const Element_1405355E0*); // 0x0000000140111C30
// iblis: differs this unit's own view of the types; same registers and sizes
// Inferred alias-safe copy append; retain the source element index across growth.
// 0x00000001405349A0
void Grow_00000001405355E0::sub_00000001405349A0(const Element_1405355E0* source){auto self=this;unsigned long long index=IndexOf(source);auto capacity=self->nCapacity&0x7fffffffffffffffull;if(self->nSize==capacity)((Vector_1405355E0*)self)->Reserve(capacity+1);auto dest=self->End();
    [&]() -> void
    {
            if(index<self->nSize)source=self->pData+index;sub_0000000140111C30(dest,source);++self->nSize;
    }();
}
