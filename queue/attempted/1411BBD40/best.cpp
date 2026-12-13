extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
// Clears the message: the child message and the bool when present, the has-bits, then each repeated entry.
struct Child_1411BBD40;
void sub_0000000140752410(Child_1411BBD40* pChild);   // 0x0000000140752410
struct Entry_1411BBD40 { void* p00; void* p08; };
void sub_0000000140A7D770(Entry_1411BBD40* pEntry);   // 0x0000000140A7D770
struct Repeated_1411BBD40 { Entry_1411BBD40* pData; unsigned long long nCount; };
struct Message_1411BBD40 { void* pVtbl; Repeated_1411BBD40* pEntries; unsigned int aHasBits[1]; char unk0x14[0x4]; Child_1411BBD40* pChild; bool b20; };
// 0x00000001411BBD40
void sub_00000001411BBD40(Message_1411BBD40* pThis)
{
    if (pThis->aHasBits[0] & 3) {
        if ((pThis->aHasBits[0] & 1) && pThis->pChild) sub_0000000140752410(pThis->pChild);
        pThis->b20 = false;
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    Repeated_1411BBD40* pEntries = pThis->pEntries;
    if (pEntries) { for (int i = 0; i < pEntries->nCount; ++i) { sub_0000000140A7D770(&pEntries->pData[i]); pEntries = pThis->pEntries; } pEntries->nCount = 0; }
}
