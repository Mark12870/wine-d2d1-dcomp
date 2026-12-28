# Wine patches

`build.sh` applies every file in `patches/` to the giang17/wine checkout before it configures, and
adds the files to the source archive it ships. Each section below says what would make the patch
unnecessary, and a probe in `probes/` tells when it has: when `upstream-commit` moves, build that
commit without the patches, and `probes/check.sh` fails, naming the patch, once a probe finds the
failure gone.

Before a patch is written or changed, compare `upstream-commit` with the head of giang17's
`d2d1-dcomp-11.0`: a newer head may fix the failure itself, retire an existing patch, or no longer
take the patches as they stand.

## dxgi-composition-frame-latency.patch

**Failure.** A composition swapchain signals its frame latency object as soon as `Present()`
returns; Windows signals it when the frame retires on a vertical blank. JUCE 8 renders a frame each
time the object fires, so its editors draw unthrottled. Several Baby Audio Humanoid editors in one
plug-in host share one GUI thread, and with four open the thread saturates: Bitwig reports the host
not responding and kills it with every instance in it (Cabinet issue 55).

**Patch.** Signals the object on the next refresh boundary of the display after a `Present()` with
a sync interval. Other swapchains, and a sync interval of 0, keep signalling at once.

**When it can go.** When giang17's branch paces the object itself. `probes/frame-latency.c`
presents through a composition swapchain, waiting on the object before each frame: today it
presents far faster than the display refreshes.

## dwrite-transformed-glyph-cache.patch

**Failure.** dwrite's glyph cache skips every glyph drawn under a transform other than identity,
so each such glyph is rasterised again on every frame, with a new FreeType size whose TrueType
program runs each time. Under the Direct2D renderer that is all scaled text.

**Patch.** Makes the transform part of the cache key, so transformed glyphs are cached like the
rest. Once they are, an old gap matters: a bitmap added to an entry its bounding box made was never
counted against the cache's size. The size now counts every bitmap, and a new entry evicts as many
old ones as it needs room for.

**When it can go.** When giang17's branch caches transformed glyphs itself.
`probes/dwrite-transformed-cache.c` rasterises the same run scaled by a transform and at the
equivalent size: today the transformed run is many times slower.

## d2d1-fill-mesh-cache.patch

**Failure.** Direct2D builds the antialiased mesh of a filled geometry again on every fill. An
editor that animates redraws the same shapes every frame, and the mesh is most of its drawing time.

**Patch.** Keeps the meshes of recent fills per device context, keyed by the fill, both
transforms, the DPI and the target size, and reuses one when the same shape is filled again.

A geometry realisation with a cache of its own keeps using it; the branch keys that cache by the
geometry's address, which is safe only while the realisation holds its geometry. An editor that
creates its paths again every frame gets new geometries at addresses freed ones had, so this cache
is keyed by the contents of the fill.

**When it can go.** When giang17's branch keeps the meshes of ordinary fills itself.
`probes/d2d1-fill-mesh-cache.c` fills the same shapes in place and then moving: today both cost the
same.
