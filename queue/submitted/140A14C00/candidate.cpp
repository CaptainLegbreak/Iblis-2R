extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);

struct Slot_140A14C00;
void sub_000000014088B2F0(Slot_140A14C00* pSlot);   // 0x000000014088B2F0
// iblis: differs 0x14088B2F0 is the list-head constructor; called here as a plain function on each slot, because a member array of that class makes our compiler call the vector constructor iterator instead of the inline countdown loop

struct Slot_140A14C00
{
    char aData[0x10];
};

struct ListNode_140A14C00
{
    ListNode_140A14C00* pNext;
    ListNode_140A14C00* pPrev;
    ListNode_140A14C00() : pNext(this), pPrev(this) {}
};

struct Object_140A14C00
{
    void* pLock;                        // 0x00
    void* p08;                          // 0x08
    ListNode_140A14C00 tList;           // 0x10
    int n20;                            // 0x20
    alignas(8) Slot_140A14C00 aSlots[3];  // 0x28
    int n58;                            // 0x58
    int n5C;                            // 0x5C
    int n60;                            // 0x60
    int n64;                            // 0x64

    Object_140A14C00();
};

// 0x0000000140A14C00
Object_140A14C00::Object_140A14C00() : p08(0)
{
    n20 = 0;
    Slot_140A14C00* pSlot = aSlots;
    for (unsigned long long n = 3; n; --n, ++pSlot)
        sub_000000014088B2F0(pSlot);
    n58 = 2;
    n5C = 3;
    n60 = 0;
    n64 = 0;
    InitializeSRWLock(this);
}
