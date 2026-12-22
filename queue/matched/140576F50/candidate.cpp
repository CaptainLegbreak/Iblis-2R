struct Record_57D790{unsigned char byte00;unsigned f04,f08,f0C,f10,f14,f18,f1C,f20,f24,f28,f2C,f30,f34,f38,f3C,f40,f44,f48,f4C,f50,f54,f58;unsigned long long word60,word68;unsigned char byte70;unsigned f74;unsigned long long word78;unsigned char byte80;unsigned f84,f88,f8C,f90,f94,f98,f9C,fA0,fA4,fA8,fAC,fB0,fB4,fB8,fBC,fC0,fC4,fC8,fCC,fD0,fD4;};
static_assert(sizeof(Record_57D790)==0xd8,"minimal observed copy view");
// 0x000000014057D790
static __declspec(noinline) Record_57D790*sub_000000014057D790(Record_57D790*self,const Record_57D790*other){
self->byte00=other->byte00;
self->f04=other->f04;
self->f08=other->f08;
self->f0C=other->f0C;
self->f10=other->f10;
self->f14=other->f14;
self->f18=other->f18;
self->f1C=other->f1C;
self->f20=other->f20;
self->f24=other->f24;
self->f28=other->f28;
self->f2C=other->f2C;
self->f30=other->f30;
self->f34=other->f34;
self->f38=other->f38;
self->f3C=other->f3C;
self->f40=other->f40;
self->f44=other->f44;
self->f48=other->f48;
self->f4C=other->f4C;
self->f50=other->f50;
self->f54=other->f54;
self->f58=other->f58;
self->word60=other->word60;
self->word68=other->word68;
self->byte70=other->byte70;
self->f74=other->f74;
self->word78=other->word78;
self->byte80=other->byte80;
self->f84=other->f84;
self->f88=other->f88;
self->f8C=other->f8C;
self->f90=other->f90;
self->f94=other->f94;
self->f98=other->f98;
self->f9C=other->f9C;
self->fA0=other->fA0;
self->fA4=other->fA4;
self->fA8=other->fA8;
self->fAC=other->fAC;
self->fB0=other->fB0;
self->fB4=other->fB4;
self->fB8=other->fB8;
self->fBC=other->fBC;
self->fC0=other->fC0;
self->fC4=other->fC4;
self->fC8=other->fC8;
self->fCC=other->fCC;
self->fD0=other->fD0;
self->fD4=other->fD4;
return self;}

struct Owner_140576F50
{
    char a00[0x38];
    Record_57D790* pBegin;                  // 0x38
    Record_57D790* pEnd;                    // 0x40
};

// Swaps the two records at the given indices.
// 0x0000000140576F50
void sub_0000000140576F50(Owner_140576F50* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_57D790& tSecond = pThis->pBegin[nSecond];
    Record_57D790& tFirst = pThis->pBegin[nFirst];
    Record_57D790 tTemp;
    sub_000000014057D790(&tTemp, &tFirst);
    tFirst = tSecond;
    tSecond = tTemp;
}
