// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_0000000140846E10(void* pPayload, void* pFirst, int nSecond);   // 0x0000000140846E10

// entt::delegate: a free function and the payload it is called with.
class Delegate_140846D70
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_140846D70() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_140846D70(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_140846D70& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_140846D70
{
    std::vector<Delegate_140846D70> aCalls;   // 0x00
};

struct Sink_140846D70
{
    int nOffset;                        // 0x00
    Signal_140846D70* pSignal;          // 0x08

    void Disconnect();
};

// 0x0000000140846D70
void Sink_140846D70::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_140846D70 tCall((Delegate_140846D70::Function)&sub_0000000140846E10);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
