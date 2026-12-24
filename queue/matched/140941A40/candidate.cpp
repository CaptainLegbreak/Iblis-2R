// Builds the eight-target state for this object's mode: every target starts from its defaults, then the modes
// that use the first one or two targets switch their fields on.
struct Obj1404B0D30
{
    int n0;
    int n4;
};

Obj1404B0D30* sub_00000001404B0D30(Obj1404B0D30* pThis);   // 0x00000001404B0D30

struct Target_140941A40
{
    unsigned char a0;   // 0x00
    unsigned char a1;   // 0x01
    unsigned char a2;   // 0x02
    unsigned char a3;   // 0x03
    unsigned char a4;   // 0x04
    unsigned char a5;   // 0x05
    unsigned char a6;   // 0x06
    unsigned char a7;   // 0x07
};

struct State_140941A40
{
    unsigned char b0;               // 0x00
    unsigned char b1;               // 0x01
    Target_140941A40 aTargets[8];   // 0x02

    State_140941A40() : b0(0), b1(0)
    {
        for (int i = 0; i < 8; i++)
            sub_00000001404B0D30((Obj1404B0D30*)&aTargets[i]);
    }
};

struct Result_140941A40
{
    unsigned long long nFlags;      // 0x00
    State_140941A40 tState;         // 0x08

    Result_140941A40(unsigned long long nFlagsIn, const State_140941A40& tStateIn) : nFlags(nFlagsIn), tState(tStateIn) {}
};

struct Object_140941A40
{
    char pad00[0x64];
    int nMode;                      // 0x64

    Result_140941A40 sub_0000000140941A40();   // 0x0000000140941A40
};

// 0x0000000140941A40
Result_140941A40 Object_140941A40::sub_0000000140941A40()
{
    State_140941A40 tState;
    unsigned long long nFlags = 0;
    switch (nMode)
    {
    case 0:
    case 1:
        tState.aTargets[0].a0 = 1;
        tState.aTargets[0].a1 = 1;
        tState.aTargets[0].a3 = 0;
        tState.aTargets[0].a4 = 1;
        tState.aTargets[0].a5 = 1;
        tState.aTargets[0].a6 = 0;
        tState.aTargets[0].a2 = 1;
        nFlags = 0x2000000;
        break;
    case 2:
    case 3:
        tState.b1 = 1;
        tState.aTargets[0].a0 = 1;
        tState.aTargets[0].a2 = 1;
        tState.aTargets[0].a3 = 0;
        tState.aTargets[0].a1 = 1;
        tState.aTargets[0].a5 = 1;
        tState.aTargets[0].a6 = 0;
        tState.aTargets[0].a4 = 1;
        tState.aTargets[1].a0 = 1;
        tState.aTargets[1].a1 = 0;
        tState.aTargets[1].a2 = 2;
        tState.aTargets[1].a3 = 0;
        tState.aTargets[1].a5 = 5;
        tState.aTargets[1].a6 = 0;
        tState.aTargets[1].a4 = 0;
        nFlags = 2;
        break;
    case 4:
        nFlags = 1;
        break;
    }
    return Result_140941A40(nFlags, tState);
}
