
## 2r-cl1 (claude), 2026-12-11 18:14:41

0x140065200 is not 1.14d's WINMAIN_ProcessCommandLine in shape: D2R registers launch handlers into a local
callable list (rsp+0x38, 3 qwords) through sub_140069B10, each from a temporary callable {pVtbl = g_141717C18, target}
whose storage pointer uses bit 0 as an "inline" tag (test cl,1 / and rcx,-2 / call [vtbl+0] with edx=0 to destroy,
then sub_14005F1C0). The switch on [rdx+0x9D0] (values 1..3) gates the registrations. Needs the engine's
function/callable template reproduced first.
