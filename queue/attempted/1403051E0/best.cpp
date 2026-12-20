// Full primary OutWild155 SpawnSpecialPresets; actualdataset input independently exact305670 tail.
using U64=unsigned long long;struct Seed{unsigned low,high;};struct Level{char prefix[0x1E4];Seed seed;char gap1EC[0xC];int id;};
int sub_00000001402F43E0(unsigned char,Level*,int); // 0x00000001402F43E0
// Whole known792B source-role ABI audit: incomingR9 never read, bothsuccess SpawnEx/fallback hardcode picked=-1. Modern3input specialization retains fixedvalue inside opaque callee.
int sub_00000001402F41E0(unsigned char,Level*,int,int,int); // 0x00000001402F41E0
// Whole known501B source-role ABI audit:5th offset read fromnewRSP8C0, no6thinput, everyTestPreset call hardcodesflags15. Opaque modern5inputs retained.
void sub_0000000140305120(unsigned char,Level*,int,int); // 0x0000000140305120
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs Source-proven full7input SpawnOutdoorPresetEx; old verified callback declarations are partialaddress-only views. Allactualinputsretained.
inline unsigned Roll(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=unsigned(n>>32);s->low=unsigned(n);return unsigned(n);}
// Equivalent common-final-call zero-extra branch and source specialization: real extra-cottage branch uses known opaque full4input API; falsebranch literalprimaryCottage has no extra-cottage draw.
inline void Cottage(unsigned char v,Level*l,int preset,int extra){if(extra){sub_0000000140305120(v,l,preset,extra);return;}if(!(Roll(&l->seed)&3))sub_00000001402F43E0(v,l,preset);sub_00000001402F43E0(v,l,preset);}
// 0x00000001403051E0
void sub_00000001403051E0(unsigned char version,Level* pLevel)
{
    switch (pLevel->id)
    {
    case 2:
        sub_00000001402F43E0(version,pLevel,0x2E);
        Cottage(version,pLevel,0x2F,0);
        sub_00000001402F41E0(version,pLevel,0x1D,-1,0);
        sub_00000001402F41E0(version,pLevel,0x1E,-1,0);
        return;

    case 3:
        Cottage(version,pLevel,0x30,1);
        sub_00000001402F41E0(version,pLevel,0x2C,-1,0);
        sub_00000001402F41E0(version,pLevel,0x1D,-1,0);
        sub_00000001402F41E0(version,pLevel,0x1E,-1,0);
        return;

    case 4:
        sub_00000001402F43E0(version,pLevel,0xA0);
        sub_00000001402F43E0(version,pLevel,0x2D);
        sub_00000001402F41E0(version,pLevel,0xA2,-1,0);
        Cottage(version,pLevel,0x2F,1);
        Cottage(version,pLevel,0x2A,0);
        sub_00000001402F41E0(version,pLevel,0x1F,-1,0);
        return;

    case 5:
        sub_00000001402F41E0(version,pLevel,0xA1,-1,0);
        sub_00000001402F41E0(version,pLevel,0x29,-1,0);
        sub_00000001402F41E0(version,pLevel,0x28,-1,0);
        Cottage(version,pLevel,0x30,1);
        Cottage(version,pLevel,0x2B,0);
        sub_00000001402F41E0(version,pLevel,0x1D,-1,0);
        sub_00000001402F41E0(version,pLevel,0x1E,-1,0);
        return;

    case 6:
        sub_00000001402F41E0(version,pLevel,0xA3,-1,0);
        sub_00000001402F41E0(version,pLevel,0x26,-1,0);
        sub_00000001402F41E0(version,pLevel,0x27,-1,0);
        Cottage(version,pLevel,0x2F,1);
        Cottage(version,pLevel,0x2A,0);
        sub_00000001402F41E0(version,pLevel,0x1D,-1,0);
        sub_00000001402F41E0(version,pLevel,0x1E,-1,0);
        return;

    case 7:
        Cottage(version,pLevel,0x30,1);
        Cottage(version,pLevel,0x2B,0);
        sub_00000001402F41E0(version,pLevel,0x1F,-1,0);
        return;

    case 17:
        sub_00000001402F3BA0(version,pLevel,1,1,0x6C,-1,false);
        return;

    case 39:
        sub_00000001402F41E0(version,pLevel,0x32,-1,0);
        sub_00000001402F41E0(version,pLevel,0x2E,-1,0);
        sub_00000001402F41E0(version,pLevel,0x1F,-1,0);
        sub_00000001402F41E0(version,pLevel,0x26,-1,0);
        sub_00000001402F41E0(version,pLevel,0x27,-1,0);
        sub_00000001402F41E0(version,pLevel,0x1D,-1,0);
        sub_00000001402F41E0(version,pLevel,0x1E,-1,0);
        return;

    default:
        return;
    }
}
