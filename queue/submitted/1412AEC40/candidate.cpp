// Ported by tools/clone_port.py from the verified 0x00000001411BB4E0 (sub_00000001411BB4E0): the same code once relocations are masked.
// Returns whether the message is initialized: the child (or the default child) when present, then every repeated item, last first.
struct Init_1411BB4E0 { virtual void f00(); virtual void f08(); virtual void f10(); virtual void f18(); virtual bool IsInitialized(); };
struct Default_1411BB4E0 { char unk0x00[0x18]; Init_1411BB4E0* pChild; };
extern Default_1411BB4E0* g_0000000141E104C8;   // 0x0000000141E104C8
// iblis: differs same global address with an opaque deletable view; the verified declaration names the base type.
struct Message_1411BB4E0 { void* pVtbl; void* p08; unsigned int aHasBits[1]; char unk0x14[0x4]; Init_1411BB4E0* pChild; Init_1411BB4E0** ppItems; int nItems; };
// 0x00000001412AEC40
bool sub_00000001412AEC40(Message_1411BB4E0* pThis)
{
    if (pThis->aHasBits[0] & 1) {
        Init_1411BB4E0* pChild = pThis->pChild ? pThis->pChild : g_0000000141E104C8->pChild;
        if (!pChild->IsInitialized()) return false;
    }
    for (int i = pThis->nItems - 1; i >= 0; --i)
        if (!pThis->ppItems[i]->IsInitialized()) return false;
    return true;
}
