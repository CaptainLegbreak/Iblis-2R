extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);

struct Slot_1409A1FF0;
void sub_0000000140819EF0(Slot_1409A1FF0* pSlot);   // 0x0000000140819EF0
// iblis: differs 0x140819EF0 is the list-head constructor; called here as a plain function on each slot, because a member array of that class makes our compiler call the vector constructor iterator instead of the inline countdown loop

struct Slot_1409A1FF0
{
    char aData[0x10];
};

struct ListNode_1409A1FF0
{
    ListNode_1409A1FF0* pNext;
    ListNode_1409A1FF0* pPrev;
    ListNode_1409A1FF0() : pNext(this), pPrev(this) {}
};

struct Object_1409A1FF0
{
    void* pLock;                        // 0x00
    void* p08;                          // 0x08
    ListNode_1409A1FF0 tList;           // 0x10
    int n20;                            // 0x20
    alignas(8) Slot_1409A1FF0 aSlots[3];  // 0x28
    int n58;                            // 0x58
    int n5C;                            // 0x5C
    int n60;                            // 0x60
    int n64;                            // 0x64

    Object_1409A1FF0();
};

// 0x00000001409A1FF0
Object_1409A1FF0::Object_1409A1FF0() : p08(0)
{
    n20 = 0;
    Slot_1409A1FF0* pSlot = aSlots;
    for (unsigned long long n = 3; n; --n, ++pSlot)
        sub_0000000140819EF0(pSlot);
    n58 = 2;
    n5C = 3;
    n60 = 0;
    n64 = 0;
    InitializeSRWLock(this);
}
