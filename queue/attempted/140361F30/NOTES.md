
## 2r-lanes0709-esk (esk), 2026-12-17 03:09:51

Recovered packed13B game packet7A, unit-type0 playerdataF0 target and canonical event dispatch. Original reads value16/y32/x32/kind32 eagerly before branch, uses two initial bytes7A/0 merged immediateWORD. Baseline plain snapshots sink insidekind branch173B; labelled barrier preserves inputs176B, cachedkind173B. Byvalue16B input183B. Volatile input labelled view gives172B but34differences due comparison scheduling and RBX lookup ahead of commandstore. Scalar inlineSend argument boundary170B; not exact. Restored same-size volatile input model with explicit non-original label, not an original volatility claim. No flags/asm.
