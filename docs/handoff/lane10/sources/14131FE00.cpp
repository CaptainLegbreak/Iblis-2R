#include <atomic>

struct Key_140095180 { const char* data; unsigned long long size; };

struct State_14131FE00
{
    char aPad00[8];
    std::atomic<int> nUses;                 // 0x08
};
struct Node_14131FE00
{
    void* pNext;                            // 0x00
    char aKey[0x28];                        // 0x08
    void* pObject;                          // 0x30
    State_14131FE00* pRep;                  // 0x38
};
struct Iterator_140095180
{
    void* node;
    void** bucket;
    void** end;
    Iterator_140095180(void* n, void** b, void** e) : node(n), bucket(b), end(e) {}
};
struct Map_140095180
{
    unsigned long long capacity;
    void** buckets;
    unsigned long long count;
    float fMaxLoad;
    Iterator_140095180 Find(const Key_140095180& key) const;   // 0x0000000140095180
};

void sub_00000001404D4910(void* pPart);   // 0x00000001404D4910
struct Map_141324D80;
struct String_140CA9E50;
int sub_0000000141324D80(Map_141324D80* pMap, const String_140CA9E50* pKey);   // 0x0000000141324D80

struct Part_14131FE00
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08
};

struct Scope_14131FE00
{
    char aPad00[0x68];
    Part_14131FE00* pParts;                 // 0x68
    unsigned long long nParts;              // 0x70
    char aPad78[8];
    Map_140095180 tNames;                   // 0x80
};

struct Name_14131FE00
{
    void* p00;                              // 0x00
    Key_140095180 tKey;                     // 0x08
};

struct Owner_14131FE00
{
    char aPad00[0x18];
    Scope_14131FE00*** pppMap;              // 0x18: a deque of scopes, 8 per block
    unsigned long long nMapSize;            // 0x20
    unsigned long long nOffset;             // 0x28
    unsigned long long nSize;               // 0x30

    Scope_14131FE00*& Back()
    {
        const unsigned long long i = nOffset + (nSize - 1);
        return pppMap[(i >> 3) & (nMapSize - 1)][i & 7];
    }
    void Forget(Name_14131FE00** ppName);
};

// Drops a name's part from the innermost scope when nobody else holds it.
// 0x000000014131FE00
void Owner_14131FE00::Forget(Name_14131FE00** ppName)
{
    if (!nSize)
        return;
    Scope_14131FE00* pScope = Back();
    if (!*ppName)
        return;
    Iterator_140095180 it = pScope->tNames.Find((*ppName)->tKey);
    Node_14131FE00* pNode = (Node_14131FE00*)it.node;
    if (pNode && pNode->pRep && pNode->pRep->nUses.load(std::memory_order_acquire) == 1)
    {
        for (Part_14131FE00* p = pScope->pParts, *pEnd = p + pScope->nParts; p != pEnd; ++p)
        {
            if (p->pObject == pNode->pObject)
            {
                sub_00000001404D4910(p);
                break;
            }
        }
        sub_0000000141324D80((Map_141324D80*)&pScope->tNames, (const String_140CA9E50*)&(*ppName)->tKey);
    }
}
