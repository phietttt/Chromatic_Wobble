# Chromatic Wobble — After Effects Plugin

## Files

| File | Purpose |
| `ChromaticWobble.h` | Param enums, version constants, entry point declaration |
| `ChromaticWobble.cpp` | GlobalSetup, ParamsSetup, Render logic |
| `ChromaticWobble.r` | PiPL resource — registers the plugin with After Effects |


## Build (Windows)

1. Open the AE SDK and copy your 3 files into a new folder under `Examples/Effect/`.
2. Open the provided `.sln` from an existing SDK example (e.g. `Skeleton`) as a template.
3. Replace its source files with yours, or add a new project using the same property sheets.
4. The SDK's property sheets handle include paths — you just need `$(AESDK_ROOT)` set.
5. Build → output is `ChromaticWobble.aex`.

## Build (macOS)

1. Copy files into a new Xcode project modelled on an SDK example.
2. Set the SDK headers path: `$(AESDK_ROOT)/Headers`.
3. Compile `ChromaticWobble.r` with Rez:
   ```
   /usr/bin/rez -i $(AESDK_ROOT)/Headers -o ChromaticWobble.rsrc ChromaticWobble.r
   ```
4. Output is `ChromaticWobble.plugin` (a macOS bundle).

---

## Install

- **Windows**: Copy `ChromaticWobble.aex` to:
  `C:\Program Files\Adobe\Adobe After Effects <version>\Support Files\Plug-ins\`

- **macOS**: Copy `ChromaticWobble.plugin` to:
  `/Library/Application Support/Adobe/Common/Plug-ins/<version>/MediaCore/`

Restart After Effects. The effect appears under **Effect > Stylize > Chromatic Wobble**.

---

## Parameters

| Parameter | Range | Description |
|-----------|-------|-------------|
| Amount | 0 – 50 px | How far R and B channels are offset |
| Angle | 0 – 360 ° | Direction of the offset |

---

## How the Render Works

```
for each pixel (x, y):
    red   pixel at (x + dx, y + dy)   // shifted forward
    green pixel at (x,      y     )   // unchanged
    blue  pixel at (x - dx, y - dy)   // shifted backward
```

where `dx = amount * cos(angle)` and `dy = amount * sin(angle)`.
