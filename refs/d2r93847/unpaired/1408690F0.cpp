// Returns, by value, entry nIndex (0..12) of the 16-byte table at +0x188, or a zeroed entry.

struct sub_00000001408690F0_Entry
{
    long long nFirst;                                // +0x00
    long long nSecond;                               // +0x08
};

struct sub_00000001408690F0_Owner
{
    char _unk0x000[0x188];
    sub_00000001408690F0_Entry aEntries[13];         // +0x188

    sub_00000001408690F0_Entry GetEntry(int nIndex);
};

// 0x00000001408690F0
sub_00000001408690F0_Entry sub_00000001408690F0_Owner::GetEntry(int nIndex)
{
    sub_00000001408690F0_Entry tEntry = {};
    if ((unsigned int)nIndex <= 12)
    {
        tEntry = aEntries[nIndex];
    }

    return tEntry;
}
