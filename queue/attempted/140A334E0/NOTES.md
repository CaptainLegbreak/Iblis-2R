
## 2r-6yyw (claude), 2026-12-22 09:36:12Z

# 2r-6yyw, Dec 22
Bundle variant of the verified 0x140A33310 (CopyCmdListImpl::End): first unlinks the bundle (0x140A38BA0 on the whole
object) when +0x20 is set; the error path returns the helper's result only when its kind is non-zero, else {0}.
Best (190 vs 194): End as an override of an interface at +0x20 of the bundle (Owner first base, ICmdList second), one
ErrorInfo local reused for both calls. Left: the original computes the whole-object pointer once (lea rsi,[rcx-0x20])
and keeps it; ours rematerialises it, and the helper's result temporary sits at rsp+0x50 instead of rcx's home slot
(+0x40), which the two-temporary version and the plain (no inheritance) version get right in turn.
