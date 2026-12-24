// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_0000000140847230(void* pPayload, void* pFirst, int nSecond);   // 0x0000000140847230

// entt::delegate: a free function and the payload it is called with.
class Delegate_140847190
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_140847190() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_140847190(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_140847190& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_140847190
{
    std::vector<Delegate_140847190> aCalls;   // 0x00
};

struct Sink_140847190
{
    int nOffset;                        // 0x00
    Signal_140847190* pSignal;          // 0x08

    void Disconnect();
};

// 0x0000000140847190
void Sink_140847190::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_140847190 tCall((Delegate_140847190::Function)&sub_0000000140847230);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
