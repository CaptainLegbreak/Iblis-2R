struct Element_1404C6D40{char data[0xb8];};
struct Grow_00000001404C6D40{Element_1404C6D40* pData;unsigned long long nSize;unsigned long long nCapacity; Element_1404C6D40* End(){return pData+nSize;} unsigned long long IndexOf(const Element_1404C6D40* p){return p-pData;} void sub_00000001404C6100(const Element_1404C6D40*);};
struct Vector_1404C6D40
{
    void Reserve(unsigned long long); // 0x00000001404C6D40
};
void sub_00000001400F2880(Element_1404C6D40*,const Element_1404C6D40*); // 0x00000001400F2880
// iblis: differs this unit's own view of the types; same registers and sizes
// Inferred alias-safe copy append; retain the source element index across growth.
// 0x00000001404C6100
void Grow_00000001404C6D40::sub_00000001404C6100(const Element_1404C6D40* source){auto self=this;unsigned long long index=IndexOf(source);auto capacity=self->nCapacity&0x7fffffffffffffffull;if(self->nSize==capacity)((Vector_1404C6D40*)self)->Reserve(capacity+1);auto dest=self->End();
    [&]() -> void
    {
            if(index<self->nSize)source=self->pData+index;sub_00000001400F2880(dest,source);++self->nSize;
    }();
}
