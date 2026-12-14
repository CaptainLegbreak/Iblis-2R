
## 2r-38pl (claude-cloud), 2026-12-14 14:46:17

# 0x14080B6D0

- The loop index lives in r11d across the call to 0x1407FCAD0 (volatile register kept live over a call): LTCG
  interprocedural register allocation, which a single-unit compile cannot reproduce. Everything else is the same
  shape: count and data pointer cached before the loop, index copied to ebx each pass, found index compared with
  g_141D38140 (the "not found" value) before the value is passed to 0x140817440 with this->+0x08.
- Best source: an inline Find helper returning the index (or g_141D38140), then the compare and call.
