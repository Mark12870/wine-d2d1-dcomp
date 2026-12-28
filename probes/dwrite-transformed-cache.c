#define COBJMACROS
#include <windows.h>
#include <initguid.h>
#include <dwrite.h>
#include <stdio.h>

static double rasterise(IDWriteFactory *factory, DWRITE_GLYPH_RUN *run, const DWRITE_MATRIX *m)
{
    static BYTE texture[1 << 20];
    LARGE_INTEGER freq, start, end;
    IDWriteGlyphRunAnalysis *analysis;
    RECT bounds;
    int i;

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);
    for (i = 0; i < 300; ++i)
    {
        IDWriteFactory_CreateGlyphRunAnalysis(factory, run, 1.0f, m, DWRITE_RENDERING_MODE_NATURAL,
                DWRITE_MEASURING_MODE_NATURAL, 0.0f, 0.0f, &analysis);
        IDWriteGlyphRunAnalysis_GetAlphaTextureBounds(analysis, DWRITE_TEXTURE_CLEARTYPE_3x1, &bounds);
        IDWriteGlyphRunAnalysis_CreateAlphaTexture(analysis, DWRITE_TEXTURE_CLEARTYPE_3x1, &bounds,
                texture, sizeof(texture));
        IDWriteGlyphRunAnalysis_Release(analysis);
    }
    QueryPerformanceCounter(&end);
    return (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
}

int main(void)
{
    static const WCHAR text[] = L"The quick brown fox jumps over the lazy dog 0123456789";
    DWRITE_MATRIX scaled = { 1.5f, 0.0f, 0.0f, 1.5f, 0.0f, 0.0f };
    UINT32 codepoints[ARRAYSIZE(text) - 1];
    UINT16 glyphs[ARRAYSIZE(text) - 1];
    IDWriteFontCollection *collection;
    IDWriteFontFamily *family;
    IDWriteFontFace *face;
    IDWriteFactory *factory;
    DWRITE_GLYPH_RUN run = { 0 };
    IDWriteFont *font;
    double identity, transformed;
    UINT32 index, i;
    BOOL exists;

    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, &IID_IDWriteFactory, (IUnknown **)&factory);
    IDWriteFactory_GetSystemFontCollection(factory, &collection, FALSE);
    if (FAILED(IDWriteFontCollection_FindFamilyName(collection, L"Tahoma", &index, &exists)) || !exists)
    {
        printf("no-font\n");
        return 0;
    }
    IDWriteFontCollection_GetFontFamily(collection, index, &family);
    IDWriteFontFamily_GetFirstMatchingFont(family, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, &font);
    IDWriteFont_CreateFontFace(font, &face);
    for (i = 0; i < ARRAYSIZE(codepoints); ++i)
        codepoints[i] = text[i];
    IDWriteFontFace_GetGlyphIndices(face, codepoints, ARRAYSIZE(codepoints), glyphs);

    run.fontFace = face;
    run.glyphCount = ARRAYSIZE(glyphs);
    run.glyphIndices = glyphs;

    run.fontEmSize = 18.0f;
    transformed = rasterise(factory, &run, &scaled);
    run.fontEmSize = 27.0f;
    identity = rasterise(factory, &run, NULL);

    printf("%s %.1f\n", transformed > 2.0 * identity ? "uncached" : "cached", transformed / identity);
    return 0;
}
