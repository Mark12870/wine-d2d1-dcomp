#define COBJMACROS
#include <windows.h>
#include <d2d1.h>
#include <wincodec.h>
#include <math.h>
#include <stdio.h>

#define SHAPES 20

static ID2D1PathGeometry *flower(ID2D1Factory *factory, float phase)
{
    ID2D1PathGeometry *path;
    ID2D1GeometrySink *sink;
    D2D1_POINT_2F begin = { 228.0f, 128.0f };
    D2D1_BEZIER_SEGMENT segment;
    float a, r;
    int i;

    ID2D1Factory_CreatePathGeometry(factory, &path);
    ID2D1PathGeometry_Open(path, &sink);
    ID2D1GeometrySink_BeginFigure(sink, begin, D2D1_FIGURE_BEGIN_FILLED);
    for (i = 1; i <= 64; ++i)
    {
        a = i * 6.2831853f / 64;
        r = 70.0f + 30.0f * sinf(a * 8 + phase);
        segment.point1 = (D2D1_POINT_2F){ 128.0f + r * cosf(a - 0.03f), 128.0f + r * sinf(a - 0.06f) };
        segment.point2 = (D2D1_POINT_2F){ 128.0f + r * cosf(a - 0.01f), 128.0f + r * sinf(a + 0.02f) };
        segment.point3 = (D2D1_POINT_2F){ 128.0f + 100.0f * cosf(a), 128.0f + 100.0f * sinf(a) };
        ID2D1GeometrySink_AddBezier(sink, &segment);
    }
    ID2D1GeometrySink_EndFigure(sink, D2D1_FIGURE_END_CLOSED);
    ID2D1GeometrySink_Close(sink);
    ID2D1GeometrySink_Release(sink);
    return path;
}

static double draw(ID2D1RenderTarget *target, ID2D1Brush *brush, ID2D1PathGeometry **shapes, BOOL move)
{
    LARGE_INTEGER freq, start, end;
    D2D1_MATRIX_3X2_F m = { { { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f } } };
    int frame, i;

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);
    for (frame = 0; frame < 30; ++frame)
    {
        if (move)
            m._31 = frame * 0.37f;
        ID2D1RenderTarget_BeginDraw(target);
        ID2D1RenderTarget_SetTransform(target, &m);
        for (i = 0; i < SHAPES; ++i)
            ID2D1RenderTarget_FillGeometry(target, (ID2D1Geometry *)shapes[i], brush, NULL);
        ID2D1RenderTarget_EndDraw(target, NULL, NULL);
    }
    QueryPerformanceCounter(&end);
    return (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
}

int main(void)
{
    D2D1_RENDER_TARGET_PROPERTIES properties = { 0 };
    D2D1_COLOR_F colour = { 0.2f, 0.6f, 0.9f, 1.0f };
    ID2D1PathGeometry *shapes[SHAPES];
    ID2D1SolidColorBrush *brush;
    IWICImagingFactory *wic;
    ID2D1RenderTarget *target;
    ID2D1Factory *factory;
    IWICBitmap *bitmap;
    double still, moving;
    int i;

    CoInitialize(NULL);
    CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&wic);
    IWICImagingFactory_CreateBitmap(wic, 256, 256, &GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnDemand, &bitmap);
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &IID_ID2D1Factory, NULL, (void **)&factory);
    if (FAILED(ID2D1Factory_CreateWicBitmapRenderTarget(factory, bitmap, &properties, &target)))
    {
        printf("no-target\n");
        return 0;
    }
    ID2D1RenderTarget_CreateSolidColorBrush(target, &colour, NULL, &brush);
    for (i = 0; i < SHAPES; ++i)
        shapes[i] = flower(factory, i * 0.3f);

    draw(target, (ID2D1Brush *)brush, shapes, FALSE);
    still = draw(target, (ID2D1Brush *)brush, shapes, FALSE);
    moving = draw(target, (ID2D1Brush *)brush, shapes, TRUE);

    printf("%s %.1f\n", moving > 1.5 * still ? "kept" : "rebuilt", moving / still);
    return 0;
}
