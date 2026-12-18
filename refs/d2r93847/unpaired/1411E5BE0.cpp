// Creates a table (0x1411E4F40, kind 7) with the hash 0x1411E5150, the equality 0x1411E5180 and the release
// 0x1411E61E0 callbacks. Written from the disassembly.

struct sub_00000001411E61E0_Object;

unsigned long long sub_00000001411E5150(const void* pData, unsigned long long nSize);   // 0x00000001411E5150
int sub_00000001411E5180(const void* pFirst, unsigned long long nFirstSize, const void* pSecond, unsigned long long nSecondSize);   // 0x00000001411E5180
void sub_00000001411E61E0(sub_00000001411E61E0_Object* pObject);   // 0x00000001411E61E0
void sub_00000001411E4F40(void* pTable, int nKind, unsigned long long (*pfHash)(const void*, unsigned long long), int (*pfEqual)(const void*, unsigned long long, const void*, unsigned long long), void (*pfRelease)(sub_00000001411E61E0_Object*));   // 0x00000001411E4F40

// 0x00000001411E5BE0
void sub_00000001411E5BE0(void* pTable)
{
    sub_00000001411E4F40(pTable, 7, sub_00000001411E5150, sub_00000001411E5180, sub_00000001411E61E0);
}
