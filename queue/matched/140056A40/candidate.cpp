int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
struct Stamp_140056A40
{
    int nValue;
    Stamp_140056A40();
};

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) Stamp_140056A40 sub_0000000140775600(void* p2, void* p3);   // 0x0000000140775600
// iblis: differs this unit uses the type it needs of it
void sub_0000000141549BE0();   // 0x0000000141549BE0

#pragma pack(push, 4)
struct Clock_140056A40
{
    int nBase;              // 0x00
    long long nElapsed;     // 0x04
    int nTicks;             // 0x0C
    long long nLast;        // 0x10
};
#pragma pack(pop)

extern Clock_140056A40 g_0000000141DCC140;   // 0x0000000141DCC140

// 0x0000000140056A40
void sub_0000000140056A40()
{
    Stamp_140056A40 tStamp = sub_0000000140775600(nullptr, nullptr);
    g_0000000141DCC140.nBase = tStamp.nValue;
    g_0000000141DCC140.nElapsed = 0;
    g_0000000141DCC140.nTicks = 0;
    g_0000000141DCC140.nLast = -1;
    atexit(sub_0000000141549BE0);
}
