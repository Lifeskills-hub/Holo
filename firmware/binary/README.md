# Firmware binary

Latest firmware: `clownfish-facewake-wifi-merged.bin`
- Size: 11856795 bytes
- SHA-256: `e82ebcc5a00f2f7f7c3d645e7f9f8908315ba64b4629a66cdbf12672a29acdb7`
- Flash address: **0x0** (merged image; overwrites everything — keep seller firmware as restore)

The binary is stored as base64 text parts because the upload path used for this repo is text-only. Rebuild the exact .bin with:

```sh
grep -h -v '^#' clownfish-facewake-wifi-merged.bin.b64.part* | base64 -d > clownfish-facewake-wifi-merged.bin
sha256sum clownfish-facewake-wifi-merged.bin
```

Verify the SHA-256 above before flashing. Face wake runs only on external power, never on battery. This build is compile-verified but untested on hardware.

Audit fixes in this build: immediate face-wake disable on unplug with power recheck before waking; queued fish commands; checked canvas allocation; centred tank in portrait/landscape; low-battery popup restored; camera preview/chat brought above tank.
