# Firmware binary

Latest firmware: `clownfish-facewake-wifi-merged.bin`
- Size: 11856795 bytes
- SHA-256: `807e8defcd16e8652c9922bc2b011e1a219a01ed285f0f42f8b3127ce3f32875`
- Flash address: **0x0** (merged image; overwrites everything — keep seller firmware as restore)

The binary is stored as base64 text parts because the upload path used for this repo is text-only. Rebuild the exact .bin with:

```sh
cat clownfish-facewake-wifi-merged.bin.b64.part* | base64 -d > clownfish-facewake-wifi-merged.bin
sha256sum clownfish-facewake-wifi-merged.bin
```

Verify the SHA-256 above before flashing. Face wake runs only on external power, never on battery. This build is compile-verified but untested on hardware.
