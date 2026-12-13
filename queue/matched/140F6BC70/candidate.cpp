// Constructor of a state block of kind 8: all fields cleared, the given value at +0x50.
struct State_F6BC70
{
    int nKind;
    void* p8;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    void* p58;
    void* p60;

    State_F6BC70(int nValue);
};

// 0x0000000140F6BC70
State_F6BC70::State_F6BC70(int nValue)
{
    n50 = nValue;
    p8 = nullptr;
    p10 = nullptr;
    p18 = nullptr;
    p20 = nullptr;
    p28 = nullptr;
    p30 = nullptr;
    p38 = nullptr;
    p40 = nullptr;
    p48 = nullptr;
    p58 = nullptr;
    p60 = nullptr;
    nKind = 8;
}
