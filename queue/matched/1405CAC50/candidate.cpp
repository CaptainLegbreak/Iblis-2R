// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_00000001405CACF0(void* pPayload, void* pFirst, int nSecond);   // 0x00000001405CACF0

// entt::delegate: a free function and the payload it is called with.
class Delegate_1405CAC50
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_1405CAC50() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_1405CAC50(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_1405CAC50& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_1405CAC50
{
    std::vector<Delegate_1405CAC50> aCalls;   // 0x00
};

struct Sink_1405CAC50
{
    int nOffset;                        // 0x00
    Signal_1405CAC50* pSignal;          // 0x08

    void Disconnect();
};

// 0x00000001405CAC50
void Sink_1405CAC50::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_1405CAC50 tCall((Delegate_1405CAC50::Function)&sub_00000001405CACF0);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
