// A lambda's body (rcx = the closure of references): places the pet (0x140501DF0) in the captured game and room at
// the captured position, with no owner. Written as the closure's operator().

struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

void sub_0000000140501DF0(D2GameStrc* pGame, D2UnitStrc* pPet, D2UnitStrc* pOwner, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140501DF0

struct sub_00000001404FE8F0_Closure
{
    void* p00;                                       // +0x00
    D2GameStrc*& pGame;                              // +0x08
    D2ActiveRoomStrc*& pRoom;                        // +0x10
    int& nX;                                         // +0x18
    int& nY;                                         // +0x20

    void operator()(D2UnitStrc* const& pPet) const;
};

// 0x00000001404FE8F0
void sub_00000001404FE8F0_Closure::operator()(D2UnitStrc* const& pPet) const
{
    sub_0000000140501DF0(pGame, pPet, nullptr, pRoom, nX, nY);
}
