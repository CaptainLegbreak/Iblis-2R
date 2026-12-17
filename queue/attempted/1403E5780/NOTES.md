
## 2r-lanes0709-esk (esk), 2026-12-17 13:09:36

Two probes182/native179. Native mode getter reads fullDWORD and compares lowAX immediate1; labelled captured-mode memcmp model retains actual null-ID fallback but compiler narrows load toWORD and comparesAX,CX after MOVECX1. Native null mode arm first, ours second. Native flag calculation uses rowRDX/maskEAX; source rowRAX/maskEDX. Signed-to-unsigned mode fixes unwanted MOVSXD but overall length unchanged. Ordinary comparison would infer unit non-null and lose observed fallback; no false original source claim. No invented callee bodies.
