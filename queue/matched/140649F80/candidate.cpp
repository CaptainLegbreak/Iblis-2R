// Wraps a three-way counter back into range, then refreshes the owner in two steps.
struct sub_0000000140649F80_Owner
{
    char unk0x000[0xA88];
    int nCycle;   // +0xA88
};

void sub_000000014064A030(sub_0000000140649F80_Owner* pThis);   // 0x000000014064A030
void sub_00000001405FD430(sub_0000000140649F80_Owner* pThis);   // 0x00000001405FD430

// 0x0000000140649F80
void sub_0000000140649F80(sub_0000000140649F80_Owner* pThis)
{
    pThis->nCycle %= 3;
    sub_000000014064A030(pThis);
    sub_00000001405FD430(pThis);
}
