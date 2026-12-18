// True when 0x14137D260 reports ready and 0x1409FC300 holds its flag for the local player's id.

bool sub_000000014137D260();   // 0x000000014137D260
// iblis: differs the caller tests al after the call: the verified body tail-calls a bool-returning function
int sub_000000014008B2D0();   // 0x000000014008B2D0
bool sub_00000001409FC300(int nPlayerId);   // 0x00000001409FC300
// iblis: differs the argument is passed as a 32-bit int here (mov ecx, eax)

// 0x00000001400BE2F0
bool sub_00000001400BE2F0()
{
    return sub_000000014137D260() && sub_00000001409FC300(sub_000000014008B2D0());
}
