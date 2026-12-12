// Returns the 16-byte entry at an index of the array at +0x7A0 (count at +0x7A8), or an empty entry when the index is
// out of range.
struct sub_0000000140678670_Entry
{
    sub_0000000140678670_Entry() : pFirst(nullptr), nSecond(0) {}

    void* pFirst;                           // 0x00
    unsigned long long nSecond;             // 0x08
};

class sub_0000000140678670_Owner
{
public:
    sub_0000000140678670_Entry GetEntry(int nIndex) const;

    char pad0x000[0x7A0];
    sub_0000000140678670_Entry* pEntries;   // 0x7A0
    unsigned long long nEntries;            // 0x7A8
};

// 0x0000000140678670
sub_0000000140678670_Entry sub_0000000140678670_Owner::GetEntry(int nIndex) const
{
    if (nIndex >= 0 && (unsigned long long)nIndex < nEntries)
    {
        return pEntries[nIndex];
    }
    return sub_0000000140678670_Entry();
}
