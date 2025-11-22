#pragma once 

#include "ExampleDescriptorHeapAllocator.hpp"

#include <list>

struct ExampleDescriptorHeapAllocator;

struct Color {
    std::uint8_t r, g, b;
};

struct Rect {
    Color color;
    std::uint32_t x, y, w, h;
};

struct SelectedRect {
    Rect p1, p2, p3, p4, p5, p6;
};

class Image;

/*
static bool onSelectedArea(Image& canvas, const std::uint32_t x, const std::uint32_t y)
{
    bool isFound = false;
    const std::uint32_t imageWidth = canvas.m_imageWidth;
    const std::uint32_t imageHeight = canvas.m_imagHeight;

    auto end = canvas.m_objectList.end();
    for (auto it = canvas.m_objectList.begin(); it != end; it++) {
        if (x > it->x && x < (it->x + imageWidth) && y > it->y && (it->y + imageHeight)) {
            isFound = true;
            canvas.m_ptrSelectedRect = it;
            canvas.drawSelectedRectangle(canvas.m_image_data, imageWidth, imageHeight, *it, 4);
            break;
        }
    }
    if (isFound == false)
        canvas.m_ptrSelectedRect = canvas.m_objectList.end();

    return isFound;
}
*/

class Image
{
    //friend bool onSelectedArea(Image& canvas, const std::uint32_t x, const std::uint32_t y);
    friend void drawShadowBox(Image& canvas, const std::int32_t x, const std::int32_t y, const std::int32_t channel);
public:
	explicit Image(const char* path_image, ExampleDescriptorHeapAllocator& descHeapAllocator, ID3D12Device* pd3Device);
	~Image();

    std::int32_t getWidth();
    std::int32_t getHeight();
    D3D12_GPU_DESCRIPTOR_HANDLE getTexture();
    
    static void drawRectangle(unsigned char* source,
        const std::uint64_t width_image, const std::uint64_t height_image,
        const Rect& rect, const std::uint32_t channels);
    
    static void drawSelectedRectangle(unsigned char* source,
        const std::uint64_t width_image, const std::uint64_t height_image,
        const Rect& rect, const std::uint32_t channels);
    
    static inline void drawLine(unsigned char* source,
        const std::uint64_t pos, const std::uint64_t limit,
        const Color& color, const std::uint32_t channels);

    
private:
    bool LoadTextureFromMemory(const void* data,
        size_t data_size,
        ID3D12Device* d3d_device,
        D3D12_CPU_DESCRIPTOR_HANDLE srv_cpu_handle,
        ID3D12Resource** out_tex_resource,
        int* out_width, int* out_height);

    bool LoadTextureFromFile(const char* file_name,
        ID3D12Device* d3d_device,
        D3D12_CPU_DESCRIPTOR_HANDLE srv_cpu_handle,
        ID3D12Resource** out_tex_resource,
        int* out_width, int* out_height);


private:
	const char* m_pathImage;
	std::int32_t m_imageWidth = 0;
	std::int32_t m_imagHeight = 0;
	ID3D12Resource* m_texture = nullptr;
	D3D12_CPU_DESCRIPTOR_HANDLE m_texture_srv_cpu_handle;
	D3D12_GPU_DESCRIPTOR_HANDLE m_texture_srv_gpu_handle;
    unsigned char* m_image_data;
    std::list<Rect> m_objectList;
    std::list<Rect>::iterator m_ptrSelectedRect = m_objectList.end();
};

static void drawShadowBox(Image& canvas, const std::int32_t x, const std::int32_t y, const std::int32_t channel)
{
    const std::int32_t width = 100;
    const std::int32_t height = 100;

    std::int32_t x_pos = x - width / 2;
    std::int32_t y_pos = y - height / 2;
    if (x_pos > 0 && y_pos > 0) {
        Rect rect{ Color{255, 255, 255}, x_pos, y_pos, width, height };
        canvas.drawSelectedRectangle(canvas.m_image_data, canvas.m_imageWidth, canvas.m_imageWidth, rect, 4);
    }
    //std::uint64_t position = (canvas.m_imageWidth * y + x) * channel;
    //std::uint32_t start_pos = position - (height / 2 * - width / 2) * channel 
}