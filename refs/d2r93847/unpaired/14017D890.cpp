// Constructs a callable storage holding a stateless callable: the tag word is 1, the 8-byte slot comes from 0x140087160
// (size 8, alignment 8) and receives the callable's vtable 0x141CD0728. Written from the disassembly as a plain function.

struct sub_000000014017CA50_Storage
{
    unsigned long long nTaggedObject;                // +0x00
};

extern const void* const g_0000000141CD0728;   // 0x0000000141CD0728
void* sub_0000000140087160(sub_000000014017CA50_Storage* pStorage, unsigned long long nSize, unsigned long long nAlign, bool bFlag);   // 0x0000000140087160

// 0x000000014017D890
sub_000000014017CA50_Storage* sub_000000014017D890(sub_000000014017CA50_Storage* pStorage)
{
    pStorage->nTaggedObject = 1;
    *static_cast<const void**>(sub_0000000140087160(pStorage, 8, 8, true)) = &g_0000000141CD0728;
    return pStorage;
}
