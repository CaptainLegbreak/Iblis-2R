// BVT "bvt_amazon": builds the named step (0x1402D1F50) on the stack, runs it (0x1402CFCA0) and destroys it
// (0x1400B32E0). Written from the disassembly.

struct sub_000000014026D760_Step
{
    void* aFields[4];                                // +0x00
};

void sub_00000001402D1F50(sub_000000014026D760_Step* pStep, const char* szName, int nFlags);   // 0x00000001402D1F50
void sub_00000001402CFCA0(sub_000000014026D760_Step* pStep);   // 0x00000001402CFCA0
void sub_00000001400B32E0(sub_000000014026D760_Step* pStep);   // 0x00000001400B32E0

// 0x000000014026D760
void sub_000000014026D760()
{
    sub_000000014026D760_Step tStep;
    sub_00000001402D1F50(&tStep, "bvt_amazon", 0);
    sub_00000001402CFCA0(&tStep);
    sub_00000001400B32E0(&tStep);
}
