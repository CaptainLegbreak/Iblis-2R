typedef long long int64_t;

struct Manager
{
    unsigned char pad0[0x516430];
    unsigned char aTimeWindow[1];            // 0x516430
};

Manager* sub_0000000140C062C0();   // 0x0000000140C062C0
bool sub_0000000140C1D7B0(void* pWindow, int64_t* pStart);   // 0x0000000140C1D7B0
bool sub_0000000140C1D870(void* pWindow, int64_t* pEnd);   // 0x0000000140C1D870
int64_t sub_0000000140C02EE0();   // 0x0000000140C02EE0

// Whether the current time (nanoseconds from 0x140C02EE0, in seconds) is inside the manager's window at 0x516430:
// at or after its start, and before its end when it has one.
// 0x0000000140D43CD0
bool sub_0000000140D43CD0()
{
    int64_t nStart = 0;
    if (!sub_0000000140C1D7B0(sub_0000000140C062C0()->aTimeWindow, &nStart))
        return false;
    int64_t nEnd = 0;
    if (!sub_0000000140C1D870(sub_0000000140C062C0()->aTimeWindow, &nEnd))
        return false;
    int64_t nNow = sub_0000000140C02EE0() / 1000000000;
    if (nNow < nStart)
        return false;
    if (nEnd && nNow >= nEnd)
        return false;
    return true;
}
