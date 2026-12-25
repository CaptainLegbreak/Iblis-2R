typedef long long int64_t;

struct Manager
{
    unsigned char pad0[0x515F60];
    unsigned char aTimeWindow[1];            // 0x515F60
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Owner_140BA2AE0;
bool sub_0000000140BA2AE0(Owner_140BA2AE0* pThis, unsigned long long* pValue);   // 0x0000000140BA2AE0
int64_t sub_0000000140B88300();   // 0x0000000140B88300

// Whether the current time (nanoseconds from 0x140B88300, in seconds) has reached the start of the manager's time
// window at 0x515F60 (this build doesn't look at an end).
// 0x0000000140CC08C0
bool sub_0000000140CC08C0()
{
    int64_t nStart = 0;
    if (!sub_0000000140BA2AE0((Owner_140BA2AE0*)(((Manager*)sub_0000000140B8B7B0())->aTimeWindow), (unsigned long long*)&nStart))
        return false;
    return sub_0000000140B88300() / 1000000000 >= nStart;
}
