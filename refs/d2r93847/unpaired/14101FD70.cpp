// Writes a 16-byte record built from the owner's two ints (+0x08, +0x0C) to where the second argument points;
// only the first eight bytes are set.

struct sub_000000014101FD70_Record
{
    int nFirst;                                      // +0x00
    int nSecond;                                     // +0x04
    long long nUnknown0x08;                          // +0x08
};

struct sub_000000014101FD70_Owner
{
    void* pUnknown;                                  // +0x00
    int nFirst;                                      // +0x08
    int nSecond;                                     // +0x0C
};

// 0x000000014101FD70
void sub_000000014101FD70(sub_000000014101FD70_Owner* pOwner, sub_000000014101FD70_Record** ppRecord)
{
    sub_000000014101FD70_Record tRecord;
    tRecord.nFirst = pOwner->nFirst;
    tRecord.nSecond = pOwner->nSecond;
    **ppRecord = tRecord;
}
