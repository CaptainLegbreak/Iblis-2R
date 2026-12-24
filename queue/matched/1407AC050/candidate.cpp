struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* pSection);

struct Item_1407AFFD0;
struct Set_1407AFFD0;
Set_1407AFFD0* sub_00000001407AFFD0(Set_1407AFFD0* pThis);   // 0x00000001407AFFD0
struct Object_1407B2B00;
Object_1407B2B00* sub_00000001407B2B00(Object_1407B2B00* pThis);   // 0x00000001407B2B00

struct ItemLink_1407AC050
{
    char unk0x00[0x40];
    Item_1407AFFD0* pNext;                  // 0x40
};

// A list of items with the set that finds them, behind a lock.
static __forceinline void Delete(Set_1407AFFD0*& p) { sub_00000001407AFFD0(p); p = nullptr; }
struct Queue_1407AC050
{
    Item_1407AFFD0* pFirst;                 // 0x00
    char unk0x08[0x28];
    CRITICAL_SECTION tLock;                 // 0x30
    Set_1407AFFD0* pSet;                    // 0x58

    void Clear()
    {
        Set_1407AFFD0* p = pSet;
        if (p)
        {
            Delete(pSet);
            Item_1407AFFD0* pItem = pFirst;
            while (pItem)
            {
                pFirst = ((ItemLink_1407AC050*)pItem)->pNext;
                sub_00000001407B2B00((Object_1407B2B00*)pItem);
                pItem = pFirst;
            }
        }
    }
    ~Queue_1407AC050()
    {
        Clear();
        DeleteCriticalSection(&tLock);
    }
};

struct Queues_1407AC050
{
    Queue_1407AC050 tFirst;                 // 0x00
    Queue_1407AC050 tSecond;                // 0x60
    Queue_1407AC050 tThird;                 // 0xC0

    ~Queues_1407AC050();
};

// Empties the three queues, then takes them apart.
// 0x00000001407AC050
Queues_1407AC050::~Queues_1407AC050()
{
    tFirst.Clear();
    tSecond.Clear();
    tThird.Clear();
}
