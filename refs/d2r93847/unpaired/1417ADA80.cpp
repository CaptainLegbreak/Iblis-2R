// Deferred call: builds the argument from +0x10 (0x140E74CA0) and calls the stored function (+0x08) with the stored
// object (+0x38). Written from the disassembly.

struct sub_00000001417ADA80_Temp
{
    void* aFields[6];
};

typedef void (*sub_00000001417ADA80_Fn)(void* pObject, void* pArg);

struct sub_00000001417ADA80_Call
{
    char _unk0x00[0x8];
    sub_00000001417ADA80_Fn pfFunction;              // +0x08
    unsigned char aArg[0x28];                        // +0x10
    void* pObject;                                   // +0x38
};

void* sub_0000000140E74CA0(sub_00000001417ADA80_Temp* pTemp, void* pSource);   // 0x0000000140E74CA0

// 0x00000001417ADA80
void sub_00000001417ADA80(sub_00000001417ADA80_Call* pCall)
{
    void* pObject = pCall->pObject;
    sub_00000001417ADA80_Fn pfFunction = pCall->pfFunction;
    sub_00000001417ADA80_Temp tTemp;
    pfFunction(pObject, sub_0000000140E74CA0(&tTemp, pCall->aArg));
}
