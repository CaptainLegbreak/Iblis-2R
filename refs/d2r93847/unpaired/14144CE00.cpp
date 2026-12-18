// Fetches the instance twice (the first result unused) and runs 0x14144C7D0 on its member at +0x46B8.

struct sub_000000014144CE00_Instance
{
    char _unk0x0000[0x46B8];
    char tMember;                                    // +0x46B8
};

sub_000000014144CE00_Instance* sub_000000014144B3F0();   // 0x000000014144B3F0
void sub_000000014144C7D0(void* pMember);   // 0x000000014144C7D0

// 0x000000014144CE00
void sub_000000014144CE00()
{
    sub_000000014144B3F0();
    sub_000000014144C7D0(&sub_000000014144B3F0()->tMember);
}
