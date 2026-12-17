
## 2r-lanes0709-esk (esk), 2026-12-17 05:48:57

267B callback wrapper with observed optional24B payload+engagement byte18 and40B callbackcapture (argument0,payload8,flag32), plus16B byvalue Room/x/y. Genuine pinned std::optional C++17 model278B omittedGS because pointer-bearing capture; explicit labelled opaque40B data capture withsamefields gives260B andGS, frame88/cookie78 versus native98/cookie88. C++14 manual optional view+inline MakeLocation270B, wrong RA/frame. No arbitrary padding added; full original template/capture ABI unresolved. Actual byvalue16B Location emits native-looking MOVAPS/MOVDQA self-copy naturally. Three scratch probes, best270 by rawlength score though260 delta7. Sourceviews explicitlynon-original; never claimed actual std::optional identity.
