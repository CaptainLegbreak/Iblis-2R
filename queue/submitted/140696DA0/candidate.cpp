// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct String_1400357E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18
    const char* Data() const { return pData; }
    unsigned long long Size() const { return nSize; }
    String_1400357E0& operator=(const String_1400357E0& s) { return assign(s.Data(), s.Size()); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Component_140511810
{
    int eMode;                              // 0x00
    char pad04[0xC];
    String_1400357E0 sName;                 // 0x10
    char pad38[0x28];
};
struct Component_140695D60
{
    char a000[0x120];
    bool bRefresh;                          // 0x120
    char pad121[7];
};
template<> template<> entt::storage_traits<entt::entity, Component_140511810>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140511810>();   // 0x0000000140511810
template<> template<> entt::storage_traits<entt::entity, Component_140695D60>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140695D60>();   // 0x0000000140695D60

class Owner_140696DA0
{
public:
    void sub_0000000140697110();   // 0x0000000140697110
    void sub_0000000140696DA0(int nUnused, int eMode);

    void* a00;                              // 0x00
    entt::registry tRegistry;               // 0x08
    char pad[0x160 - sizeof(entt::registry)];
    int eMode;                              // 0x168
    entt::entity nEntity;                   // 0x16C
    char pad170[0x20];
    String_1400357E0 sName;                 // 0x190
};
static_assert(sizeof(entt::registry) <= 0x160);

// Sets the mode: remembers the entity that has the mode component, marks the others for a refresh in modes 2 and 5,
// writes the mode to the component and takes its name.
// 0x0000000140696DA0
void Owner_140696DA0::sub_0000000140696DA0(int nUnused, int eNew)
{
    eMode = eNew;
    nEntity = *tRegistry.view<Component_140511810>().begin();
    if (eNew == 2 || eNew == 5)
    {
        for (auto&& [nOther, tComponent] : tRegistry.view<Component_140695D60>().each())
            tComponent.bRefresh = true;
    }
    Component_140511810& tComponent = tRegistry.get<Component_140511810>(nEntity);
    tComponent.eMode = eNew;
    sName = tComponent.sName;
    sub_0000000140697110();
}
