// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_000000014063AAE0(void* pPayload, void* pFirst, int nSecond);   // 0x000000014063AAE0

// entt::delegate: a free function and the payload it is called with.
class Delegate_14063AA40
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_14063AA40() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_14063AA40(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_14063AA40& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_14063AA40
{
    std::vector<Delegate_14063AA40> aCalls;   // 0x00
};

struct Sink_14063AA40
{
    int nOffset;                        // 0x00
    Signal_14063AA40* pSignal;          // 0x08

    void Disconnect();
};

// 0x000000014063AA40
void Sink_14063AA40::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_14063AA40 tCall((Delegate_14063AA40::Function)&sub_000000014063AAE0);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
