#define COBJMACROS
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_3.h>
#include <stdio.h>

int main(void)
{
    DXGI_SWAP_CHAIN_DESC1 desc = { 64, 64, DXGI_FORMAT_B8G8R8A8_UNORM, FALSE, { 1, 0 },
            DXGI_USAGE_RENDER_TARGET_OUTPUT, 2, DXGI_SCALING_STRETCH, DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL,
            DXGI_ALPHA_MODE_PREMULTIPLIED, DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT };
    DEVMODEW mode = { .dmSize = sizeof(mode) };
    LARGE_INTEGER freq, start, end;
    IDXGISwapChain1 *swapchain;
    IDXGISwapChain2 *waitable;
    IDXGIFactory2 *factory;
    IDXGIDevice *dxgi;
    IDXGIAdapter *adapter;
    ID3D11Device *device;
    HANDLE event;
    double rate;
    int i;

    if (FAILED(D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
            NULL, 0, D3D11_SDK_VERSION, &device, NULL, NULL)))
    {
        printf("no-device\n");
        return 0;
    }
    ID3D11Device_QueryInterface(device, &IID_IDXGIDevice, (void **)&dxgi);
    IDXGIDevice_GetAdapter(dxgi, &adapter);
    IDXGIAdapter_GetParent(adapter, &IID_IDXGIFactory2, (void **)&factory);
    if (FAILED(IDXGIFactory2_CreateSwapChainForComposition(factory, (IUnknown *)device, &desc, NULL, &swapchain)))
    {
        printf("no-swapchain\n");
        return 0;
    }
    IDXGISwapChain1_QueryInterface(swapchain, &IID_IDXGISwapChain2, (void **)&waitable);
    event = IDXGISwapChain2_GetFrameLatencyWaitableObject(waitable);

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);
    for (i = 0; i < 120; ++i)
    {
        WaitForSingleObject(event, 1000);
        IDXGISwapChain1_Present(swapchain, 1, 0);
    }
    QueryPerformanceCounter(&end);
    rate = 120.0 * freq.QuadPart / (end.QuadPart - start.QuadPart);

    if (!EnumDisplaySettingsW(NULL, ENUM_CURRENT_SETTINGS, &mode) || mode.dmDisplayFrequency <= 1)
        mode.dmDisplayFrequency = 60;
    printf("%s %.0f %lu\n", rate > 1.5 * mode.dmDisplayFrequency ? "unpaced" : "paced", rate,
            mode.dmDisplayFrequency);
    return 0;
}
