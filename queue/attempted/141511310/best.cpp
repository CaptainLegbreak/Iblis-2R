struct Seed_141511310;
unsigned int sub_00000001400ADDD0(Seed_141511310*); // 0x00000001400ADDD0
extern Seed_141511310 g_0000000141EBDAF0; // 0x0000000141EBDAF0
extern const float cOne_141511310; // 0x0000000141822600
extern const float cScale_141511310; // 0x000000014182226C
struct Callback_141511310{virtual void Slot0();virtual void Invoke(int);};
struct Probability_141511310{char unk0[8];float fChance;int unkC;float fMin,fMax;};
// 0x0000000141511310
bool sub_0000000141511310(Probability_141511310* pThis,Callback_141511310* pCallback)
{
 bool bAccept;
 if(pThis->fChance==cOne_141511310)bAccept=true;
 else if(pThis->fChance==0.0f)bAccept=false;
 else {float fMax=pThis->fMax,fMin=pThis->fMin;unsigned int nRandom=sub_00000001400ADDD0(&g_0000000141EBDAF0)&0x7fffff;float fValue=((float)nRandom*cScale_141511310)*(fMax-fMin)+fMin;bAccept=pThis->fChance>=fValue;}
 if(bAccept){pCallback->Invoke(0);return true;}return false;
}


