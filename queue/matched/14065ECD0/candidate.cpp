struct Handle_14065ECD0
{
    int nId;    // 0x00
};

struct Entry_140078AF0
{
    unsigned char pad00[0x28];
    int nTarget;    // 0x28
};

void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460
extern bool g_0000000141E076D9;   // 0x0000000141E076D9
extern bool g_0000000141E076DB;   // 0x0000000141E076DB

class Table_14065ECD0
{
public:
    Handle_14065ECD0 sub_000000014065ECD0(Handle_14065ECD0* pHandle);
};

void sub_00000001405E4FD0(Table_14065ECD0* pThis);   // 0x00000001405E4FD0
extern unsigned long long g_0000000141C817B8;   // 0x0000000141C817B8
// iblis: differs the same object, under the type this unit uses
int sub_00000001404B4670();   // 0x00000001404B4670
void sub_00000001404B92E0();   // 0x00000001404B92E0
void sub_00000001404B4520();   // 0x00000001404B4520
void sub_00000001405E5400();   // 0x00000001405E5400
void sub_000000014009ECD0();   // 0x000000014009ECD0
void sub_0000000140134E20();   // 0x0000000140134E20
void sub_00000001404B4F60();   // 0x00000001404B4F60
struct Manager_140C088E0
{
    char pad00[0x46B8];
    char t46B8[1];                          // 0x46B8
};
Manager_140C088E0* sub_0000000140C088E0();   // 0x0000000140C088E0
// iblis: differs the same parameters, under the types this unit uses
void sub_0000000140C0A3F0(void* pThis);   // 0x0000000140C0A3F0

// Takes the handle's id, refreshes the table, keeps the flag only while the other flag is set, then returns the id its entry forwards to, releasing both.
// 0x000000014065ECD0
Handle_14065ECD0 Table_14065ECD0::sub_000000014065ECD0(Handle_14065ECD0* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    Handle_14065ECD0 tResult;
    sub_00000001405E4FD0(this);
    if (!g_0000000141C817B8 && sub_00000001404B4670())
    {
        sub_00000001404B92E0();
        sub_00000001404B4520();
        sub_00000001405E5400();
        sub_000000014009ECD0();
        sub_0000000140134E20();
        sub_00000001404B4F60();
        sub_0000000140C088E0();
        sub_0000000140C0A3F0(sub_0000000140C088E0()->t46B8);
    }
    g_0000000141E076DB = !g_0000000141E076D9 ? false : g_0000000141E076DB;
    Entry_140078AF0* pEntry = ((Entry_140078AF0*)sub_000000014007A5A0(nId));
    if (pEntry == nullptr)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_000000014007A460(0);
    }
    sub_000000014007A460(nId);
    return tResult;
}
