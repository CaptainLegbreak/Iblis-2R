struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* pSection);

struct Item_1408210F0;
struct Set_1408210F0;
Set_1408210F0* sub_00000001408210F0(Set_1408210F0* pThis);   // 0x00000001408210F0
struct Object_140823C20;
Object_140823C20* sub_0000000140823C20(Object_140823C20* pThis);   // 0x0000000140823C20

struct ItemLink_14081D170
{
    char unk0x00[0x40];
    Item_1408210F0* pNext;                  // 0x40
};

// A list of items with the set that finds them, behind a lock.
static __forceinline void Delete(Set_1408210F0*& p) { sub_00000001408210F0(p); p = nullptr; }
struct Queue_14081D170
{
    Item_1408210F0* pFirst;                 // 0x00
    char unk0x08[0x28];
    CRITICAL_SECTION tLock;                 // 0x30
    Set_1408210F0* pSet;                    // 0x58

    void Clear()
    {
        Set_1408210F0* p = pSet;
        if (p)
        {
            Delete(pSet);
            Item_1408210F0* pItem = pFirst;
            while (pItem)
            {
                pFirst = ((ItemLink_14081D170*)pItem)->pNext;
                sub_0000000140823C20((Object_140823C20*)pItem);
                pItem = pFirst;
            }
        }
    }
    ~Queue_14081D170()
    {
        Clear();
        DeleteCriticalSection(&tLock);
    }
};

struct Queues_14081D170
{
    Queue_14081D170 tFirst;                 // 0x00
    Queue_14081D170 tSecond;                // 0x60
    Queue_14081D170 tThird;                 // 0xC0

    ~Queues_14081D170();
};

// Empties the three queues, then takes them apart.
// 0x000000014081D170
Queues_14081D170::~Queues_14081D170()
{
    tFirst.Clear();
    tSecond.Clear();
    tThird.Clear();
}
