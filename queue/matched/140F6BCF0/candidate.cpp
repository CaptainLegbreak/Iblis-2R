// Constructor of a state block of kind 0x40: all fields cleared.
struct State_F6BCF0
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

    State_F6BCF0();
};

// 0x0000000140F6BCF0
State_F6BCF0::State_F6BCF0()
    : nKind(0x40), p8(nullptr), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), p30(nullptr), p38(nullptr), p40(nullptr), p48(nullptr), n50(0), p58(nullptr), p60(nullptr)
{
}
