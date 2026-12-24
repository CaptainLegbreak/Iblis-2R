// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_00000001405CB170(void* pPayload, void* pFirst, int nSecond);   // 0x00000001405CB170

// entt::delegate: a free function and the payload it is called with.
class Delegate_1405CB0D0
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_1405CB0D0() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_1405CB0D0(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_1405CB0D0& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_1405CB0D0
{
    std::vector<Delegate_1405CB0D0> aCalls;   // 0x00
};

struct Sink_1405CB0D0
{
    int nOffset;                        // 0x00
    Signal_1405CB0D0* pSignal;          // 0x08

    void Disconnect();
};

// 0x00000001405CB0D0
void Sink_1405CB0D0::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_1405CB0D0 tCall((Delegate_1405CB0D0::Function)&sub_00000001405CB170);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
