# wine-d2d1-dcomp

Automatic builds of [giang17/wine](https://github.com/giang17/wine) for JUCE 8 plugin GUIs.

The builds are made for [Cabinet](https://github.com/Mark12870/cabinet), which runs them inside the
GNOME 50 runtime. This repository is not related to mklnln/wine-d2d1-dcomp.

Each build applies the patches in `patches/` and is named after the giang17/wine commit it builds. Building that
commit again with different patches adds `-p2`, `-p3` and so on. `PATCHES.md` says what each one fixes and when it can go. A push that changes
`patches/` or `upstream-commit` builds the giang17/wine commit named in `upstream-commit`, unless it is released.
The Patches workflow probes giang17/wine without them every week its branch has moved, and fails when one is no
longer needed.

Wine is licensed under the LGPL 2.1 or later, and so is this repository; see `LICENSE`.
