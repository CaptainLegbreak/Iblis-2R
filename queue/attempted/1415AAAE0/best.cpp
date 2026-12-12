// Body of a runtime exception filter funclet: accepts two exception codes.

struct Record { unsigned int nCode; };

// 0x00000001415AAAE0
int sub_00000001415AAAE0(Record** ppRecord)
{
    return (*ppRecord)->nCode - 0xC0000005u <= 1;
}
