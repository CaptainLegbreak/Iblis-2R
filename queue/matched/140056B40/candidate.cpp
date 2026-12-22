int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
struct Stamp_140056B40
{
    int nValue;
    Stamp_140056B40();
};

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) Stamp_140056B40 sub_00000001407E6720(void* p2, void* p3);   // 0x00000001407E6720
// iblis: differs this unit uses the type it needs of it
void sub_00000001415D8400();   // 0x00000001415D8400

#pragma pack(push, 4)
struct Clock_140056B40
{
    int nBase;              // 0x00
    long long nElapsed;     // 0x04
    int nTicks;             // 0x0C
    long long nLast;        // 0x10
};
#pragma pack(pop)

extern Clock_140056B40 g_0000000141EBB510;   // 0x0000000141EBB510

// 0x0000000140056B40
void sub_0000000140056B40()
{
    Stamp_140056B40 tStamp = sub_00000001407E6720(nullptr, nullptr);
    g_0000000141EBB510.nBase = tStamp.nValue;
    g_0000000141EBB510.nElapsed = 0;
    g_0000000141EBB510.nTicks = 0;
    g_0000000141EBB510.nLast = -1;
    atexit(sub_00000001415D8400);
}
