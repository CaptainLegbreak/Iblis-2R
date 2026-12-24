// 0x000000014050B540
void* sub_000000014050B540();
// 0x000000014050B430
void* sub_000000014050B430();
// 0x000000014050B320
void* sub_000000014050B320();
// 0x000000014050B210
void* sub_000000014050B210();

struct sub_00000001404E2850_Entries
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
};

// 0x00000001404E2850
void* sub_00000001404E2850(long long nIndex)
{
    sub_00000001404E2850_Entries tEntries = { sub_000000014050B540(), sub_000000014050B430(), sub_000000014050B320(), sub_000000014050B210() };
    return (&tEntries.p0)[nIndex];
}
