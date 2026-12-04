# Simple Zygisk Module (`srs_krmobile_boot`)

Zygisk module built via GitHub Actions to load `libpubgm.so` for `com.pubg.krmobile` on rooted devices with Zygisk enabled.

## Repository Files

* `build.cpp` — Zygisk module source targeting `com.pubg.krmobile`.
* `.github/workflows/simple.yml` — Workflow that compiles `arm64-v8a.so` with Android NDK `r27c` and packages `srs_simple_module.zip`.

## Usage

1. Run **Simple Zygisk Build** from the **Actions** tab.
2. Download the **`srs_simple_module`** artifact once the workflow finishes.
3. Flash the resulting module ZIP in your root manager and reboot.
4. 
