
## 2r-mkh0 (esk), 2026-12-16 21:22:34

Scoped288B temporary/active flag invokes real08B440 cleanup after copy/publish. Same GS frame as original. All four probes161/157B: raw channel cast, typed Manager member, scoped Channel::Post inline helper, integer address view. Original saves computed channel manager+5162F0 inRDI before temporary constructor; ours saves manager baseRDI and repeats/folds offsets at publish/flag access/flush, accounting extra four bytes. Need actual channel getter/source context. Ordinary typed-member source restored; no non-original diagnostic casts/helper retained. Compatibility: guarded documented original image; recovered pages excluded.
