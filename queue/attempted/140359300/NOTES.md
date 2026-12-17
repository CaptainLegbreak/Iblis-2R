
## 2r-lanes0709-esk (esk), 2026-12-16 17:50:19

Game action dispatch resolves player GUID via140377260 then walks+0x158 list links; if input byte enabled, calls14034CB80(game,unit,action+0x28,true,action+0x40,action+0x10). Original keeps actionr9, gamer10, enabledr11 and GUIDr8 across140377260: known-callee LTCG register clobbers. Normal compile180 B/173 normalized vs145. Experiment exposing exact verified140377260 body with noinline to preserve retailcall worsens190 B/183 and is rejected. Retained normal declaration and explicit action fields. This is same interprocedural blocker as ACT2Q6 notes, not an unknown inlinebody.
