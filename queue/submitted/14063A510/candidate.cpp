// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_000000014063A5B0(void* pPayload, void* pFirst, int nSecond);   // 0x000000014063A5B0

// entt::delegate: a free function and the payload it is called with.
class Delegate_14063A510
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_14063A510() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_14063A510(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_14063A510& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_14063A510
{
    std::vector<Delegate_14063A510> aCalls;   // 0x00
};

struct Sink_14063A510
{
    int nOffset;                        // 0x00
    Signal_14063A510* pSignal;          // 0x08

    void Disconnect();
};

// 0x000000014063A510
void Sink_14063A510::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_14063A510 tCall((Delegate_14063A510::Function)&sub_000000014063A5B0);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
