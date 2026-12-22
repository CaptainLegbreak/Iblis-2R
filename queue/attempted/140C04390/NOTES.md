
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:17:08Z

# 0x140C04390 (chat channel display name: localized TradeChat/GameChat/LobbyButton for types 3/4/5, else own name)

candidate.cpp matches byte for byte up to the end; one byte long because the image tail-jumps to 0x140069E00 (assign)
while ours calls and returns: the key view's address escapes into 0x1404C3C50, which stops MSVC's tail call here.
The image shares one stack slot for the three keys (so the key is a temporary or one local) and still tail-calls.
Tried: one shared local, the shared local in a scope that ends before the call, a temporary bound to a const&
helper. (0x140D25A50 got its tail call back from a scope; not here.)
