struct Seed_141482CD0;
unsigned int sub_000000014009D050(Seed_141482CD0*); // 0x000000014009D050
extern Seed_141482CD0 g_0000000141DCE810; // 0x0000000141DCE810
extern const float cOne_141482CD0; // 0x0000000141735940
extern const float cScale_141482CD0; // 0x00000001417355AC
struct Callback_141482CD0{virtual void Slot0();virtual void Invoke(int);};
struct Probability_141482CD0{char unk0[8];float fChance;int unkC;float fMin,fMax;};
// 0x0000000141482CD0
bool sub_0000000141482CD0(Probability_141482CD0* pThis,Callback_141482CD0* pCallback)
{
 bool bAccept;
 if(pThis->fChance==cOne_141482CD0)bAccept=true;
 else if(pThis->fChance==0.0f)bAccept=false;
 else {float fMax=pThis->fMax,fMin=pThis->fMin;unsigned int nRandom=sub_000000014009D050(&g_0000000141DCE810)&0x7fffff;float fValue=((float)nRandom*cScale_141482CD0)*(fMax-fMin)+fMin;bAccept=pThis->fChance>=fValue;}
 if(bAccept){pCallback->Invoke(0);return true;}return false;
}


