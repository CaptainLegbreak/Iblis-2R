typedef long long int64_t;

struct Manager
{
    unsigned char pad0[0x516430];
    unsigned char aTimeWindow[1];            // 0x516430
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Owner_140BA2AE0;
bool sub_0000000140BA2AE0(Owner_140BA2AE0* pThis, unsigned long long* pValue);   // 0x0000000140BA2AE0
bool sub_0000000140BA2BA0(Owner_140BA2AE0* pThis, unsigned long long* pEnd);   // 0x0000000140BA2BA0
int64_t sub_0000000140B88300();   // 0x0000000140B88300

// Whether the current time (nanoseconds from 0x140B88300, in seconds) is inside the manager's window at 0x516430:
// at or after its start, and before its end when it has one.
// 0x0000000140CC08C0
bool sub_0000000140CC08C0()
{
    int64_t nStart = 0;
    if (!sub_0000000140BA2AE0((Owner_140BA2AE0*)(((Manager*)sub_0000000140B8B7B0())->aTimeWindow), (unsigned long long*)&nStart))
        return false;
    int64_t nEnd = 0;
    if (!sub_0000000140BA2BA0((Owner_140BA2AE0*)(((Manager*)sub_0000000140B8B7B0())->aTimeWindow), (unsigned long long*)&nEnd))
        return false;
    int64_t nNow = sub_0000000140B88300() / 1000000000;
    if (nNow < nStart)
        return false;
    if (nEnd && nNow >= nEnd)
        return false;
    return true;
}
